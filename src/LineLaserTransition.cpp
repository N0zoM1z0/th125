#include "LineLaserTransition.hpp"
#include "LaserRibbonVector.hpp"
#include "LaserManagerLifecycle.hpp"
#include "BulletReward.hpp"
#include "MainRuntime.hpp"

namespace
{
struct LineTransitionMotion
{
    unsigned char unknown000[0xc];
    int state;
    unsigned char unknown010[0x50 - 0x10];
    CameraVector position, velocity;
    float angle, length;
    unsigned char unknown070[0x44c - 0x70];
    int protection;
    unsigned char unknown450[0x47a - 0x450];
    short color;
};
typedef char TransitionColorOffset[(offsetof(LineTransitionMotion, color) == 0x47a) ? 1 : -1];

__forceinline void EmitLineTransitionEffect(const CameraVector &at, int script)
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
    AppendActiveAnimation(vm);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
}
__forceinline CameraVector SumTransitionPosition(const CameraVector &origin, const CameraVector &offset)
{
    CameraVector result;
    result.x = origin.x + offset.x;
    result.y = origin.y + offset.y;
    result.z = origin.z + offset.z;
    return result;
}
__forceinline bool OutsideRewardField(const CameraVector &at)
{
    return at.x + 32.0 <= -192.0 || at.x - 32.0 >= 192.0 ||
        at.y + 32.0 <= 0.0 || at.y - 32.0 >= 448.0;
}
}

// Retire the line by visiting each sixteen-unit segment. Each visited
// segment produces an animation; rewards require the field-margin check.
int LineLaserTransitionView::Transition(int emitRewards, int respectProtection)
{
    LineTransitionMotion &motion = *reinterpret_cast<LineTransitionMotion *>(this);
    if (respectProtection && motion.protection) return 0;
    int count = 0;
    float distance = 8.0f;
    LaserRibbonVectorView step;
    step.FromAngleMagnitude(motion.angle, 8.0f);
    step.z = 0.0f;
    CameraVector at;
    at = SumTransitionPosition(motion.position, step);
    step.x += step.x;
    step.y += step.y;
    step.z += step.z;
    if (16.0 < static_cast<double>(motion.length))
    {
        do
        {
            ++count;
            EmitLineTransitionEffect(at, motion.color * 2 + 4);
            if (emitRewards && !OutsideRewardField(at))
                SpawnBulletReward(reinterpret_cast<const BulletVectorView *>(&at), -1);
            at.x += step.x;
            at.y += step.y;
            at.z += step.z;
            distance += 16.0;
        } while (distance + 8.0 < static_cast<double>(motion.length));
    }
    motion.state = 1;
    return count;
}
