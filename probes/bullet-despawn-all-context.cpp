#include "BulletTransform.hpp"
#include "LaserManagerArea.hpp"

void DespawnAllBullets();

extern "C" int __stdcall BulletDespawnAllProbe(int emitRewards)
{
    DespawnAllBullets();
    return TransitionActiveLasers(emitRewards);
}
