#include "CurvedLaserTransition.hpp"
#include "BulletReward.hpp"
#include "BulletCapture.hpp"
typedef int (CurvedLaserTransitionView::*TransitionSlot)(int, int);
TransitionSlot volatile g_CurvedTransitionSlot = &CurvedLaserTransitionView::Transition;
extern "C" int __stdcall CurvedLaserTransitionProbe(CurvedLaserTransitionView *laser,
    int emitRewards, int respectProtection, BulletManagerTransformView *manager,
    const BulletVectorView *point, int color)
{
    if (laser) return (laser->*g_CurvedTransitionSlot)(emitRewards, respectProtection);
    if (manager) return ClearCapturedBullets(manager);
    return SpawnBulletReward(point, color);
}
