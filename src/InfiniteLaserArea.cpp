#include "InfiniteLaserArea.hpp"
#include "LaserRibbonVector.hpp"
#include "LaserManagerLifecycle.hpp"
#include "BulletReward.hpp"
#include "AngleMath.hpp"
#include "LaserPlayfield.hpp"
#include "MainRuntime.hpp"
#include <math.h>
#include <new>
#include <string.h>

namespace
{
struct AreaMotionView
{
    unsigned char unknown000[0x50];
    CameraVector origin, velocity;
    float angle, length, width, speed, travel;
    unsigned char remove;
};
struct AreaConfigView
{
    CameraVector origin;
    float angle, lengthCap, length, travelCap, width, speed;
    short type, color;
    float originOffset;
    unsigned int copiedFlag : 1;
    unsigned char unknown030[0x1e0 - 0x30];
    int spawnSound, reflectionSound;
};
struct AreaConfigOwner
{
    unsigned char unknown000[0x450];
    short baseType, baseColor;
    unsigned char unknown454[0x20];
    float travelCap;
    unsigned char unknown478[0x4a4 - 0x478];
    short type, color;
    unsigned int unused4a8 : 1;
    unsigned int inheritedFlag : 1;
};
typedef char InfiniteAreaTravelOffset[(offsetof(AreaConfigOwner, travelCap) == 0x474 && offsetof(AreaConfigOwner, type) == 0x4a4 && offsetof(AreaConfigOwner, color) == 0x4a6) ? 1 : -1];
typedef char AreaMotionRemoveOffset[(offsetof(AreaMotionView, remove) == 0x7c) ? 1 : -1];
typedef char AreaConfigLayout[(sizeof(AreaConfigView) == 0x1e8 &&
    offsetof(AreaConfigView, lengthCap) == 0x10 &&
    offsetof(AreaConfigView, color) == 0x26) ? 1 : -1];

__forceinline CameraVector AddPosition(const CameraVector &a, const CameraVector &b)
{
    CameraVector result = {a.x + b.x, a.y + b.y, a.z + b.z};
    return result;
}
__forceinline CameraVector ScalePosition(const CameraVector &v, float scale)
{
    CameraVector result = {v.x * scale, v.y * scale, v.z * scale};
    return result;
}
__forceinline bool OutsideAreaField(const CameraVector &at)
{
    return at.x + 32.0 <= -192.0 || at.x - 32.0 >= 192.0 ||
        at.y + 32.0 <= 0.0 || at.y - 32.0 >= 448.0;
}
__forceinline AnimationVmId EmitAreaEffect(const CameraVector &at, int script)
{
    AnimationDocumentView *document = g_PlayerCameraLaserScore->document;
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    ++reinterpret_cast<AnimationCreationDocumentView *>(document)->creationCount;
    CreatedAnimationVmView *vm = AllocateAnimationVm();
    vm->flags2 |= 2;
    vm->layer = 23;
    vm->position.x = at.x + 128.0 + 192.0;
    vm->position.y = at.y + 16.0;
    vm->position.z = at.z;
    InitializeDocumentAnimation(vm, document, script);
    AnimationVmId id;
    id = AppendActiveAnimation(vm);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    return id;
}

}

// Remove selected samples from an infinite beam. The leading surviving
// run remains infinite; later surviving runs are emitted as new line lasers.
int InfiniteLaserAreaView::ApplyArea(const CameraVector *center, float radius,
    unsigned int flags, int respectProtection)
{
    if (respectProtection && base.captureGate) return 0;

    AreaMotionView &motion = *reinterpret_cast<AreaMotionView *>(&base);
    AreaConfigOwner *configured = reinterpret_cast<AreaConfigOwner *>(this);
    CameraVector origin = motion.origin;
    float distance = 8.0f;
    int hits = 0, count = 0;
    unsigned char selected[256];
    memset(selected, 0, sizeof(selected));

    LaserRibbonVectorView step;
    step.z = 0.0f;
    step.FromAngleMagnitude(motion.angle, 8.0f);
    CameraVector at;
    at = AddPosition(motion.origin, step);
    at.z = 0.0f;
    step.x += step.x;
    step.y += step.y;
    step.z += step.z;
    radius *= radius;
    if (16.0 < static_cast<double>(motion.length))
    {
        do
        {
            float squared = (center->x - at.x) * (center->x - at.x) +
                (center->y - at.y) * (center->y - at.y);
            if (!(squared > radius))
            {
                ++hits;
                selected[count] = 1;
                if ((flags & 1) && !OutsideAreaField(at))
                {
                    float currentSquared = (center->x - at.x) * (center->x - at.x) +
                        (center->y - at.y) * (center->y - at.y);
                    if (currentSquared <= radius)
                        SpawnBulletReward(reinterpret_cast<const BulletVectorView *>(&at), -1);
                }
                if (!OutsideAreaField(at))
                    EmitAreaEffect(at, configured->color * 2 + 4);
            }
            ++count;
            at.x += step.x;
            at.y += step.y;
            at.z += step.z;
            distance += 16.0;
        } while (distance + 8.0 < static_cast<double>(motion.length));
    }
    if (hits)
    {

        int index = 0;
        while (index < count && selected[index]) ++index;
        if (index)
            motion.length = 0.0f;
        else
        {
            int kept = 0;
            while (index < count && !selected[index])
            {
                ++index;
                ++kept;
            }
            if (index >= count) return hits;
            motion.length = static_cast<float>(kept * 16.0);
        }

        while (index < count)
        {
            while (index < count && selected[index]) ++index;
            if (index >= count) break;
            int start = index, run = 0;
            while (index < count && !selected[index])
            {
                ++index;
                ++run;
            }
            at = AddPosition(origin, ScalePosition(step, static_cast<float>(start)));
            if (!OutsideAreaField(at))
            {
                AreaConfigView settings;
                memset(&settings, 0, sizeof(settings));
                settings.origin = at;
                settings.lengthCap = settings.length = static_cast<float>(run * 16.0);
                settings.type = configured->type;
                settings.speed = 8.0f;
                settings.color = configured->color;
                settings.angle = motion.angle;
                settings.width = motion.width;
                settings.travelCap = static_cast<float>(configured->travelCap - static_cast<float>(start) * 16.0);

                PlayerCameraLaserScoreView *manager = g_PlayerCameraLaserScore;
                int &activeCount = manager->count;
                if (activeCount < 256)
                {
                    if (static_cast<int>(++manager->nextId) < 0x10000)
                        manager->nextId = 0x10000;
                    void *storage = ::operator new(sizeof(LineLaserView));
                    LaserDataCaptureView *laser = storage ? &(new (storage) LineLaserView)->base : 0;
                    laser->id = manager->nextId;
                    LaserDataCaptureView *previous = manager->tail;
                    laser->previous = previous;
                    previous->next = laser;
                    ++activeCount;
                    manager->tail = laser;
                    typedef void (__thiscall *Initialize)(LaserDataCaptureView *, const AreaConfigView *);
                    reinterpret_cast<Initialize>(laser->vtable->initialize)(laser, &settings);
                }
            }
        }
    }
    return hits;
}

// Photo-frame version of ApplyArea; see the line laser for the two cursors.
int InfiniteLaserAreaView::ClearRectangle(const CameraVector *center,
    const CameraVector *size, float angle, int spawnRewards, int respectProtection)
{
    if (respectProtection && base.captureGate) return 0;

    AreaMotionView &motion = *reinterpret_cast<AreaMotionView *>(&base);
    AreaConfigOwner *configured = reinterpret_cast<AreaConfigOwner *>(this);
    CameraVector origin = motion.origin;
    float distance = 8.0f;
    int hits = 0, count = 0;
    unsigned char selected[256];
    memset(selected, 0, sizeof(selected));

    const float relativeX = motion.origin.x - center->x;
    const float relativeY = motion.origin.y - center->y;
    const float rotation = -angle;
    const float sine = sinf(rotation);
    const float cosine = cosf(rotation);
    CameraVector local;
    local.x = relativeX * cosine - relativeY * sine;
    local.y = relativeX * sine + relativeY * cosine;

    LaserRibbonVectorView localStep;
    localStep.FromAngleMagnitude(NormalizeAngle(motion.angle - angle), 8.0f);
    localStep.z = 0.0f;
    const float halfWidth = size->x * 0.5;
    const float halfHeight = size->y * 0.5;
    CameraVector localAt;
    localAt.x = localStep.x + local.x;
    localAt.y = localStep.y + local.y;
    localStep.x += localStep.x;
    localStep.y += localStep.y;
    localStep.z += localStep.z;

    LaserRibbonVectorView step;
    step.FromAngleMagnitude(motion.angle, 8.0f);
    step.z = 0.0f;
    CameraVector at;
    at = AddPosition(motion.origin, step);
    at.z = 0.0f;
    step.x += step.x;
    step.y += step.y;
    step.z += step.z;
    if (16.0 <= static_cast<double>(motion.length))
    {
        do
        {
            if (!(localAt.x < -halfWidth || localAt.x > halfWidth ||
                localAt.y < -halfHeight || localAt.y > halfHeight))
            {
                ++hits;
                selected[count] = 1;
                if (spawnRewards &&
                    !reinterpret_cast<const LaserCapturePosition *>(&at)->OutsidePlayfield(32.0f, 32.0f))
                    SpawnBulletReward(reinterpret_cast<const BulletVectorView *>(&at), -1);
                const short type = configured->baseType;
                if (type < 17 || type == 29 || type == 31)
                    EmitAreaEffect(at, configured->color * 2 + 0x135);
                else if (type < 26 || type == 30)
                    EmitAreaEffect(at, configured->color * 2 + 0x155);
                else if (type < 28)
                    EmitAreaEffect(at, configured->color * 2 + 0x165);
            }
            ++count;
            at.x += step.x;
            at.y += step.y;
            at.z += step.z;
            localAt.x += localStep.x;
            localAt.y += localStep.y;
            distance += 16.0;
        } while (distance + 8.0 <= static_cast<double>(motion.length));
    }
    if (hits)
    {
        int index = 0;
        while (index < count && selected[index]) ++index;
        if (index)
            motion.length = 0.0f;
        else
        {
            int kept = 0;
            while (index < count && !selected[index])
            {
                ++index;
                ++kept;
            }
            if (index >= count) return hits;
            motion.length = static_cast<float>(kept * 16.0);
        }

        while (index < count)
        {
            while (index < count && selected[index]) ++index;
            if (index >= count) break;
            int start = index, run = 0;
            while (index < count && !selected[index])
            {
                ++index;
                ++run;
            }
            AreaConfigView settings;
            memset(&settings, 0, sizeof(settings));
            settings.lengthCap = settings.length = static_cast<float>(run * 16.0);
            settings.origin = AddPosition(origin, ScalePosition(step, static_cast<float>(start)));
            settings.type = configured->type;
            settings.speed = 8.0f;
            settings.color = configured->color;
            settings.angle = motion.angle;
            settings.width = motion.width;
            settings.travelCap = static_cast<float>(configured->travelCap - static_cast<float>(start) * 16.0);
            settings.copiedFlag = configured->inheritedFlag;
            settings.spawnSound = -1;
            settings.reflectionSound = -1;
            settings.originOffset = 0.0f;

            PlayerCameraLaserScoreView *manager = g_PlayerCameraLaserScore;
            int &activeCount = manager->count;
            if (activeCount < 256)
            {
                if (static_cast<int>(++manager->nextId) < 0x10000)
                    manager->nextId = 0x10000;
                void *storage = ::operator new(sizeof(LineLaserView));
                LaserDataCaptureView *laser = storage ? &(new (storage) LineLaserView)->base : 0;
                laser->id = manager->nextId;
                LaserDataCaptureView *previous = manager->tail;
                laser->previous = previous;
                previous->next = laser;
                ++activeCount;
                manager->tail = laser;
                typedef void (__thiscall *Initialize)(LaserDataCaptureView *, const AreaConfigView *);
                reinterpret_cast<Initialize>(laser->vtable->initialize)(laser, &settings);
            }
        }
    }
    return hits;
}
