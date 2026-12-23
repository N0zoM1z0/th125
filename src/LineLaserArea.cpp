#include "LineLaserArea.hpp"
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
    float angle, lengthCap, length, travelCap;
    unsigned char unknown01c[0x26 - 0x1c];
    short color;
    unsigned char unknown028[0x1e8 - 0x28];
};
struct AreaConfigOwner
{
    unsigned char unknown000[0x450];
    short type, color;
    AreaConfigView input;
};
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

// Classify equally spaced points on the beam, then preserve each contiguous
// unselected run. The original uses a fixed 256-point selection buffer.
int LineLaserAreaView::ApplyArea(const CameraVector *center, float radius,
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
    if (16.0 <= static_cast<double>(motion.length))
    {
        do
        {
            float squared = (center->x - at.x) * (center->x - at.x) +
                (center->y - at.y) * (center->y - at.y);
            if (!(squared > radius))
            {
                selected[count] = 1;
                ++hits;
                if ((flags & 1) && !OutsideAreaField(at))
                    SpawnBulletReward(reinterpret_cast<const BulletVectorView *>(&at), -1);
                EmitAreaEffect(at, configured->input.color * 2 + 4);
            }
            ++count;
            at.x += step.x;
            at.y += step.y;
            at.z += step.z;
            distance += 16.0;
        } while (distance + 8.0 <= static_cast<double>(motion.length));
    }
    if (!hits) return hits;
    if (hits >= count)
    {
        motion.remove = 1;
        return hits;
    }

    int index = 0;
    while (index < count && selected[index]) ++index;
    if (index)
    {
        CameraVector offset = ScalePosition(step, static_cast<float>(index));
        motion.origin.x += offset.x;
        motion.origin.y += offset.y;
        motion.origin.z = offset.z + motion.origin.z;
        float removed = static_cast<float>(index) * 16.0f;
        motion.length -= removed;
        if (!(motion.length > 24.0f))
        {
            motion.remove = 1;
            return hits;
        }
        configured->input.lengthCap = motion.length;
        motion.travel = removed;
    }

    int kept = 0;
    while (index < count && !selected[index])
    {
        ++index;
        ++kept;
    }
    if (index >= count) return hits;
    float keptLength = static_cast<float>(kept) * 16.0f;
    configured->input.lengthCap -= motion.length - keptLength;
    motion.length = keptLength;
    if (keptLength < 24.0f) motion.remove = 1;
    PlayerCameraLaserScoreView *manager = g_PlayerCameraLaserScore;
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
        AreaConfigView settings = configured->input;
        settings.lengthCap = settings.length = static_cast<float>(run) * 16.0f;
        if (settings.length > 24.0f)
        {
            settings.origin = AddPosition(origin, ScalePosition(step, static_cast<float>(start)));
            if (manager->count < 256)
            {
                if (static_cast<int>(++manager->nextId) < 0x10000)
                    manager->nextId = 0x10000;
                void *storage = ::operator new(sizeof(LineLaserView));
                LaserDataCaptureView *laser = storage ? &(new (storage) LineLaserView)->base : 0;
                laser->id = manager->nextId;
                LaserDataCaptureView *previous = manager->tail;
                laser->previous = previous;
                previous->next = laser;
                ++manager->count;
                manager->tail = laser;
                typedef void (__thiscall *Initialize)(LaserDataCaptureView *, const AreaConfigView *);
                reinterpret_cast<Initialize>(laser->vtable->initialize)(laser, &settings);
                manager = g_PlayerCameraLaserScore;
            }
        }
    }
    return hits;
}

// The same split as ApplyArea, classified against the photo frame instead of a
// circle. Points are tested in the frame's own axes while a second cursor walks
// the beam in playfield space.
int LineLaserAreaView::ClearRectangle(const CameraVector *center,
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
                const short type = configured->type;
                if (type < 17 || type == 29 || type == 31)
                    EmitAreaEffect(at, configured->input.color * 2 + 0x135);
                else if (type < 26 || type == 30)
                    EmitAreaEffect(at, configured->input.color * 2 + 0x155);
                else if (type < 28)
                    EmitAreaEffect(at, configured->input.color * 2 + 0x165);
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
    if (!hits) goto done;
    if (hits >= count)
    {
        motion.remove = 1;
        return hits;
    }

    int index = 0;
    while (index < count && selected[index]) ++index;
    if (index)
    {
        CameraVector offset = ScalePosition(step, static_cast<float>(index));
        motion.origin.x += offset.x;
        motion.origin.y += offset.y;
        motion.origin.z = offset.z + motion.origin.z;
        float removed = static_cast<float>(index) * 16.0f;
        motion.length -= removed;
        if (!(motion.length > 24.0f))
        {
            motion.remove = 1;
            return hits;
        }
        configured->input.lengthCap = motion.length;
        motion.travel = removed;
    }

    int kept = 0;
    while (index < count && !selected[index])
    {
        ++index;
        ++kept;
    }
    if (index >= count) return hits;
    float keptLength = static_cast<float>(kept) * 16.0f;
    configured->input.lengthCap -= motion.length - keptLength;
    motion.length = keptLength;
    if (keptLength < 24.0f) motion.remove = 1;
    PlayerCameraLaserScoreView *manager = g_PlayerCameraLaserScore;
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
        AreaConfigView settings = configured->input;
        settings.lengthCap = settings.length = static_cast<float>(run) * 16.0f;
        if (settings.length > 24.0f)
        {
            settings.origin = AddPosition(origin, ScalePosition(step, static_cast<float>(start)));
            if (manager->count < 256)
            {
                if (static_cast<int>(++manager->nextId) < 0x10000)
                    manager->nextId = 0x10000;
                void *storage = ::operator new(sizeof(LineLaserView));
                LaserDataCaptureView *laser = storage ? &(new (storage) LineLaserView)->base : 0;
                laser->id = manager->nextId;
                LaserDataCaptureView *previous = manager->tail;
                laser->previous = previous;
                previous->next = laser;
                ++manager->count;
                manager->tail = laser;
                typedef void (__thiscall *Initialize)(LaserDataCaptureView *, const AreaConfigView *);
                reinterpret_cast<Initialize>(laser->vtable->initialize)(laser, &settings);
                manager = g_PlayerCameraLaserScore;
            }
        }
    }
done:
    return hits;
}
