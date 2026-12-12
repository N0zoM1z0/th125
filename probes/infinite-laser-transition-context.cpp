#include "InfiniteLaserTransition.hpp"
#include "BulletReward.hpp"
#include "BulletCapture.hpp"
typedef int (InfiniteLaserTransitionView::*TransitionSlot)(int, int);
TransitionSlot volatile g_InfiniteTransitionSlot = &InfiniteLaserTransitionView::Transition;
extern "C" int __stdcall InfiniteLaserTransitionProbe(InfiniteLaserTransitionView *laser,
    int emitRewards, int respectProtection, BulletManagerTransformView *manager,
    const BulletVectorView *point, int color)
{
    if (laser) return (laser->*g_InfiniteTransitionSlot)(emitRewards, respectProtection);
    if (manager) return ClearCapturedBullets(manager);
    return SpawnBulletReward(point, color);
}
