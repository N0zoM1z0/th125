#include "BulletTransform.hpp"

// The script-wide cancellation visits the active pool, leaving free
// and already-despawning bullets alone.
void DespawnAllBullets()
{
    BulletTransformView *bullet = g_BulletManager->bullets;
    int remaining = 2000;
    do
    {
        if (bullet->state != 0 && bullet->state != 3)
            BeginBulletDespawn(bullet);
        ++bullet;
    } while (--remaining);
}
