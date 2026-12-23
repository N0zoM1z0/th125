#include "LineLaserArea.hpp"
#include "BulletReward.hpp"
#include "BulletCapture.hpp"

typedef int (LineLaserAreaView::*AreaSlot)(const CameraVector *, float, unsigned int, int);
AreaSlot volatile g_LineLaserAreaSlot = &LineLaserAreaView::ApplyArea;

typedef int (LineLaserAreaView::*RectangleSlot)(const CameraVector *,
    const CameraVector *, float, int, int);
RectangleSlot volatile g_LineLaserRectangleSlot = &LineLaserAreaView::ClearRectangle;

extern "C" int __stdcall LineLaserRectangleProbe(LineLaserAreaView *laser,
    const CameraVector *center, const CameraVector *size, float angle,
    int spawnRewards, int respectProtection)
{
    return (laser->*g_LineLaserRectangleSlot)(center, size, angle, spawnRewards,
        respectProtection);
}

extern "C" int __stdcall LineLaserAreaProbe(LineLaserAreaView *laser,
    const CameraVector *center, float radius, unsigned int flags, int respectProtection,
    BulletManagerTransformView *manager, const BulletVectorView *point, int color)
{
    if (laser) return (laser->*g_LineLaserAreaSlot)(center, radius, flags, respectProtection);
    if (manager) return ClearCapturedBullets(manager);
    return SpawnBulletReward(point, color);
}
