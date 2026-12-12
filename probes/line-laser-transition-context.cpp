#include "LineLaserTransition.hpp"
#include "BulletReward.hpp"
#include "BulletCapture.hpp"
typedef int (LineLaserTransitionView::*TransitionSlot)(int, int);
TransitionSlot volatile g_LineTransitionSlot = &LineLaserTransitionView::Transition;
extern "C" int __stdcall LineLaserTransitionProbe(LineLaserTransitionView *laser,
    int emitRewards, int respectProtection, BulletManagerTransformView *manager,
    const BulletVectorView *point, int color)
{
    if (laser) return (laser->*g_LineTransitionSlot)(emitRewards, respectProtection);
    if (manager) return ClearCapturedBullets(manager);
    return SpawnBulletReward(point, color);
}
