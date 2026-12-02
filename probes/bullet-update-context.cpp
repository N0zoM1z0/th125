// Diagnostic context for the real per-bullet update owner.
#include "BulletUpdate.hpp"
extern "C" int __stdcall BulletUpdateProbe(BulletTransformView *bullet)
{
    return UpdateBullet(bullet);
}
