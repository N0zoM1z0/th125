#include "InfiniteLaserArea.hpp"
#include "BulletReward.hpp"
#include "BulletCapture.hpp"

typedef int (InfiniteLaserAreaView::*AreaSlot)(const CameraVector *, float, unsigned int, int);
AreaSlot volatile g_InfiniteLaserAreaSlot = &InfiniteLaserAreaView::ApplyArea;

extern "C" int __stdcall InfiniteLaserAreaProbe(InfiniteLaserAreaView *laser,
    const CameraVector *center, float radius, unsigned int flags, int respectProtection,
    BulletManagerTransformView *manager, const BulletVectorView *point, int color)
{
    if (laser) return (laser->*g_InfiniteLaserAreaSlot)(center, radius, flags, respectProtection);
    if (manager) return ClearCapturedBullets(manager);
    return SpawnBulletReward(point, color);
}
