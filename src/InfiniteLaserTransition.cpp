#include "InfiniteLaserTransition.hpp"
#include "LaserRibbonVector.hpp"
#include "LaserManagerLifecycle.hpp"
#include "BulletReward.hpp"
#include "MainRuntime.hpp"

namespace
{
struct InfiniteTransitionMotion
{
    unsigned char unknown000[0xc];
    int state;
    unsigned char unknown010[0x50 - 0x10];
    CameraVector position, velocity;
    float angle, length;
    unsigned char unknown070[0x44c - 0x70];
    int protection;
    unsigned char unknown450[0x4a6 - 0x450];
    short color;
};
typedef char TransitionColorOffset[(offsetof(InfiniteTransitionMotion, color) == 0x4a6) ? 1 : -1];

__forceinline AnimationVmId EmitInfiniteTransitionEffect(const CameraVector &at, int script)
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
__forceinline CameraVector SumTransitionPosition(const CameraVector &origin, const CameraVector &offset)
{
    CameraVector result;
    result.x = origin.x + offset.x;
    result.y = origin.y + offset.y;
    result.z = origin.z + offset.z;
    return result;
}
__forceinline bool OutsideEffectField(const CameraVector &at)
{
    return at.x + 16.0 <= -192.0 || at.x - 16.0 >= 192.0 ||
        at.y + 16.0 <= 0.0 || at.y - 16.0 >= 448.0;
}
__forceinline bool OutsideRewardField(const CameraVector &at)
{
    return at.x + 32.0 <= -192.0 || at.x - 32.0 >= 192.0 ||
        at.y + 32.0 <= 0.0 || at.y - 32.0 >= 448.0;
}
}

// Infinite beams count every segment, but clip the animation and reward
// emission to the playfield. Rewards have the larger exclusion margin.
int InfiniteLaserTransitionView::Transition(int emitRewards, int respectProtection)
{
    InfiniteTransitionMotion &motion = *reinterpret_cast<InfiniteTransitionMotion *>(this);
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
            if (!OutsideEffectField(at))
            {
                EmitInfiniteTransitionEffect(at, motion.color * 2 + 4);
                if (emitRewards && !OutsideRewardField(at))
                    SpawnBulletReward(reinterpret_cast<const BulletVectorView *>(&at), -1);
            }
            at.x += step.x;
            at.y += step.y;
            at.z += step.z;
            distance += 16.0;
        } while (distance + 8.0 < static_cast<double>(motion.length));
    }
    motion.state = 1;
    return count;
}
