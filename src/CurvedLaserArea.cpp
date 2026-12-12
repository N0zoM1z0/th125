#include "CurvedLaserArea.hpp"
#include "LaserManagerLifecycle.hpp"
#include "BulletReward.hpp"
#include "MainRuntime.hpp"
#include <string.h>

namespace
{
__forceinline AnimationVmId EmitCurvedAreaEffect(const BulletVectorView &at, int script)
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

// Remove the selected end or prefix of a curve. When a hit divides the
// curve, keep the suffix after the first selected run, unless there is
// no surviving suffix, in which case keep the original leading run.
int CurvedLaserAreaView::ApplyArea(const CameraVector *center, float radius,
    unsigned int rewards, int respectProtection)
{
    if (respectProtection && base.captureGate) return 0;
    unsigned char selected[256];
    int hits = 0;
    memset(selected, 0, sizeof(selected));
    radius *= radius;

    const CurvedLaserCapturePointView *point = points;
    int count = 0;
    for (; count < config.pointCount; ++point, ++count)
    {
        LaserCapturePosition at = point->position;
        float squared = (center->x - at.x) * (center->x - at.x) +
            (center->y - at.y) * (center->y - at.y);
        if (!(squared > radius))
        {
            ++hits;
            selected[count] = 1;
            if (count % 3 == 0)
            {
                if (rewards && !at.OutsidePlayfield(32.0f, 32.0f))
                    SpawnBulletReward(&at, -1);
                EmitCurvedAreaEffect(at, config.color * 2 + 4);
            }
        }
    }
    if (hits)
    {
        if (hits >= count)
        {
            base.remove = 1;
            return hits;
        }
        else
        {
            int index = 0;
            while (index < count && selected[index]) ++index;
            if (index)
            {
                for (int destination = 0; destination < config.pointCount - index; ++destination)
                    points[destination] = points[destination + index];
                config.pointCount -= index;
            }
            else
            {
                int kept = 0;
                while (index < count && !selected[index]) { ++index; ++kept; }
                if (index < count && kept)
                {
                    while (index < count && selected[index]) ++index;
                    if (index >= count)
                        config.pointCount = kept;
                    else
                    {
                        for (int destination = 0; destination < config.pointCount - index; ++destination)
                            points[destination] = points[destination + index];
                        config.pointCount -= index;
                    }
                }
            }
        }
    }
    return hits;
}
