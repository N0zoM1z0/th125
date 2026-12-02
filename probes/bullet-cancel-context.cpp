#include "BulletCancel.hpp"
extern "C" int __stdcall BulletCancelProbe(BulletTransformView *bullet,
    const BulletVectorView *position, const BulletVectorView *size, float angle, float radius)
{
    int result = BeginBulletDespawn(bullet);
    result += BeginBulletCaptureRestore(bullet);
    result += CancelBulletsNear(position, radius);
    result += CancelCullableBulletsNear(position, radius);
    result += CancelBulletsInRectangle(position, size, angle);
    SelectCapturedBullets(position, size, angle);
    return result + CountNearbyBulletPoints(position, radius);
}
