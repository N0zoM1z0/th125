#pragma once
#include "BulletTransform.hpp"

int __stdcall SpawnSingleBullet(BulletManagerTransformView *manager,
    BulletSpawnPattern *pattern, int index1, int index2, float angleToPlayer);
