#include "LaserManagerArea.hpp"
#include "BulletCancel.hpp"

// Script commands apply the same circle to bullets and lasers, with
// separate reward and no-reward cases.
extern "C" int __stdcall LaserManagerAreaProbe(int operation, const CameraVector *center, float radius)
{
    const BulletVectorView *position = reinterpret_cast<const BulletVectorView *>(center);
    if (operation == 0)
    {
        CancelBulletsNear(position, radius);
        return ApplyLaserArea(center, radius, 1);
    }
    if (operation == 1)
    {
        CancelBulletsNear(position, radius);
        return ApplyLaserArea(center, radius, 0);
    }
    if (operation == 2)
    {
        CancelCullableBulletsNear(position, radius);
        return ApplyLaserArea(center, radius, 1);
    }
    if (operation == 3)
    {
        CancelCullableBulletsNear(position, radius);
        return ApplyLaserArea(center, radius, 0);
    }
    if (operation == 4) return TransitionActiveLasers(1);
    return TransitionActiveLasers(0);
}
