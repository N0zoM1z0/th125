#include "CurvedLaserCapture.hpp"
#include "BulletReward.hpp"
#include "MainRuntime.hpp"
#include <new>
#include <stdlib.h>
#include <string.h>

struct CurvedLaserCaptureManagerView
{
    unsigned char unknown000[0x464];
    LaserDataCaptureView *tail;
    int count;
    unsigned int nextId;
};

typedef char LaserCaptureConfigSize[(sizeof(CurvedLaserConfigView) == 0x1e8) ? 1 : -1];
typedef char LaserCaptureColorOffset[(offsetof(CurvedLaserConfigView, color) == 0x1a) ? 1 : -1];
typedef char LaserCaptureCountOffset[(offsetof(CurvedLaserConfigView, pointCount) == 0x1c) ? 1 : -1];
typedef char LaserCaptureActionOffset[(offsetof(CurvedLaserConfigView, actions) == 0x1e0) ? 1 : -1];
typedef char LaserCaptureAgeOffset[(offsetof(LaserDataCaptureView, age) == 0x3c) ? 1 : -1];
typedef char LaserCaptureRemoveOffset[(offsetof(LaserDataCaptureView, remove) == 0x7c) ? 1 : -1];
typedef char LaserCaptureIdOffset[(offsetof(LaserDataCaptureView, id) == 0x80) ? 1 : -1];
typedef char LaserCaptureGateOffset[(offsetof(LaserDataCaptureView, captureGate) == 0x44c) ? 1 : -1];
typedef char LaserCaptureConfigOffset[(offsetof(CurvedLaserCaptureView, config) == 0x454) ? 1 : -1];
typedef char LaserCaptureBodyOffset[(offsetof(CurvedLaserCaptureView, body) == 0x63c) ? 1 : -1];
typedef char LaserCaptureHeadOffset[(offsetof(CurvedLaserCaptureView, head) == 0xaf8) ? 1 : -1];
typedef char LaserCapturePointsOffset[(offsetof(CurvedLaserCaptureView, points) == 0xfb4) ? 1 : -1];
typedef char LaserCaptureActionsOffset[(offsetof(CurvedLaserCaptureView, actions) == 0xfbc) ? 1 : -1];
typedef char LaserCaptureObjectSize[(sizeof(CurvedLaserCaptureView) == 0xff8) ? 1 : -1];
typedef char LaserCapturePointSize[(sizeof(CurvedLaserCapturePointView) == 0x20) ? 1 : -1];

struct PlayerCameraLaserScoreView;
extern PlayerCameraLaserScoreView *g_PlayerCameraLaserScore;
extern const CurvedLaserCaptureVtable g_LaserCurveInfVtable;
int __stdcall CheckRotatedCapturePoint(float x, float y, float width, float height,
    float angle, float pointX, float pointY);

static __forceinline CurvedLaserCaptureView *ConstructSplit(void *memory)
{
    if (!memory) return 0;
    CurvedLaserCaptureView *split = static_cast<CurvedLaserCaptureView *>(memory);
    new (&split->base) LaserDataCaptureView;
    split->base.vtable = &g_LaserCurveInfVtable;
    memset(&split->config, 0, sizeof(split->config));
    new (split->body) CreatedAnimationVmView;
    new (split->head) CreatedAnimationVmView;
    return split;
}

static __forceinline void CreateCaptureEffect(const LaserCapturePosition &position, int script)
{
    AnimationDocumentView *document = g_BulletManager->document;
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }

    ++reinterpret_cast<AnimationCreationDocumentView *>(document)->creationCount;
    CreatedAnimationVmView *vm = AllocateAnimationVm();
    vm->flags2 |= 2;
    vm->layer = 23;
    vm->position.x = static_cast<float>(position.x + 128.0 + 192.0);
    vm->position.y = static_cast<float>(position.y + 16.0);
    vm->position.z = position.z;
    InitializeDocumentAnimation(vm, document, script);
    AppendActiveAnimation(vm);

    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
}

int CurvedLaserCaptureView::Capture(const CameraVector *center, const CameraVector *extent,
    float angle, int rewards, int checkGate)
{
    if (checkGate && base.captureGate) return 0;

    int captured = 0;
    unsigned char *hit = static_cast<unsigned char *>(malloc(config.pointCount));
    int pointCount = config.pointCount;
    memset(hit, 0, pointCount);

    CurvedLaserCapturePointView *point = points;
    int tested = 0;
    if (pointCount > 0)
    {
        do
        {
            LaserCapturePosition position = point->position;
            if (CheckRotatedCapturePoint(center->x, center->y, extent->x, extent->y,
                angle, position.x, position.y))
            {
                ++captured;
                hit[tested] = 1;
                if (tested % 3 == 0)
                {
                    if (rewards && !position.OutsidePlayfield(32.0f, 32.0f))
                        SpawnBulletReward(&position, -1);
                    CreateCaptureEffect(position, 2 * config.color + 0x135);
                }
            }
            ++point;
            ++tested;
        } while (tested < config.pointCount);
    }

    if (captured)
    {
        if (captured >= config.pointCount)
        {
            base.remove = 1;
            if (hit) free(hit);
            return captured;
        }

        int first = 0;
        pointCount = config.pointCount;
        while (first < pointCount && hit[first]) ++first;
        if (first)
        {
            // Shift the capture markers; point positions are generated from age.
            for (int i = first; i < pointCount; ++i)
                hit[i - first] = hit[i];

            StageTimerView &age = base.age;
            float frames = static_cast<float>(-first);
            age.previous = age.current;
            if (!(*age.scale > static_cast<double>(0.99f) && *age.scale < 1.01f))
                frames = *age.scale * frames;
            age.fraction += frames;
            age.current = static_cast<int>(age.fraction);

            config.pointCount -= first;
            if (config.pointCount < 4)
            {
                base.remove = 1;
                if (hit) free(hit);
                return captured;
            }
        }

        int end = 0;
        while (end < config.pointCount && !hit[end]) ++end;
        int index = end;
        if (index < config.pointCount)
        {
            CurvedLaserCaptureManagerView *manager =
                reinterpret_cast<CurvedLaserCaptureManagerView *>(g_PlayerCameraLaserScore);
            do
            {
                while (index < config.pointCount && hit[index]) ++index;
                if (index >= tested || index >= config.pointCount) break;

                int start = index;
                int length = 0;
                while (index < config.pointCount && !hit[index])
                {
                    ++index;
                    ++length;
                }
                if (length >= 4)
                {
                    CurvedLaserConfigView spawn = config;
                    spawn.pointCount = length;
                    spawn.sound = -1;
                    spawn.actions = &actions;
                    spawn.startFrame = base.age.fraction - start;
                    if (manager->count < 256)
                    {
                        if (static_cast<int>(++manager->nextId) < 0x10000)
                            manager->nextId = 0x10000;
                        CurvedLaserCaptureView *split =
                            ConstructSplit(::operator new(sizeof(CurvedLaserCaptureView)));
                        split->base.id = manager->nextId;
                        split->base.previous = manager->tail;
                        manager->tail->next = &split->base;
                        manager->tail = &split->base;
                        ++manager->count;
                        split->base.vtable->initialize(split, &spawn);
                        manager = reinterpret_cast<CurvedLaserCaptureManagerView *>(g_PlayerCameraLaserScore);
                    }
                }
            } while (index < config.pointCount);
        }

        if (end >= 4) config.pointCount = end;
        else base.remove = 1;
    }
    if (hit) free(hit);
    return captured;
}
