#include "BulletCapture.hpp"
#include "BulletUpdate.hpp"
extern "C" int __stdcall BulletCaptureProbe(BulletManagerTransformView *manager,
    BulletTransformView *bullet)
{
    RemoveBullet(bullet);
    return ClearCapturedBullets(manager);
}
