#include "CurvedLaserArea.hpp"
#include "BulletReward.hpp"
#include "BulletCapture.hpp"

typedef int (CurvedLaserAreaView::*AreaSlot)(const CameraVector *, float, unsigned int, int);
AreaSlot volatile g_CurvedLaserAreaSlot = &CurvedLaserAreaView::ApplyArea;

extern "C" int __stdcall CurvedLaserAreaProbe(CurvedLaserAreaView *laser,
    const CameraVector *center, float radius, unsigned int flags, int respectProtection,
    BulletManagerTransformView *manager, const BulletVectorView *point, int color)
{
    if (laser) return (laser->*g_CurvedLaserAreaSlot)(center, radius, flags, respectProtection);
    if (manager) return ClearCapturedBullets(manager);
    return SpawnBulletReward(point, color);
}
