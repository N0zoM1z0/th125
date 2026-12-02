#include "BulletReward.hpp"
#include "BulletCapture.hpp"

extern "C" int __stdcall BulletRewardProbe(BulletManagerTransformView *manager,
    const BulletVectorView *position, int color)
{
    int result = SpawnBulletReward(position, color);
    return result + ClearCapturedBullets(manager);
}
