#include "BulletSpawn.hpp"
extern "C" int __stdcall BulletSpawnProbe(BulletManagerTransformView *manager,
    BulletSpawnPattern *pattern, int index1, int index2, float angleToPlayer)
{
    int result = SpawnSingleBullet(manager, pattern, index1, index2, angleToPlayer);
    return result + SpawnBulletPattern(pattern);
}
