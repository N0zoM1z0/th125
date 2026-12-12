#include "CurvedLaserTransition.hpp"
#include "LaserManagerLifecycle.hpp"
#include "BulletReward.hpp"
#include "MainRuntime.hpp"

namespace
{
struct CurvedTransitionState
{
    unsigned char unknown000[0xc];
    int state;
};
__forceinline AnimationVmId EmitCurvedTransitionEffect(const BulletVectorView &at, int script)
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
__forceinline bool OutsideRewardField(const BulletVectorView &at)
{
    return at.x + 32.0 <= -192.0 || at.x - 32.0 >= 192.0 ||
        at.y + 32.0 <= 0.0 || at.y - 32.0 >= 448.0;
}
}

// Sample every third node of the curved beam. The original visits all
// nodes, but only sampled nodes emit the retirement animation and reward.
int CurvedLaserTransitionView::Transition(int emitRewards, int respectProtection)
{
    if (respectProtection && base.captureGate) return 0;
    int index = 0;
    const CurvedLaserCapturePointView *point = points;
    for (; index < config.pointCount; ++point, ++index)
    {
        BulletVectorView at = point->position;
        if (index % 3) continue;
        if (emitRewards && !OutsideRewardField(at))
            SpawnBulletReward(&at, -1);
        EmitCurvedTransitionEffect(at, config.color * 2 + 4);
    }
    reinterpret_cast<CurvedTransitionState *>(&base)->state = 1;
    return 0;
}
