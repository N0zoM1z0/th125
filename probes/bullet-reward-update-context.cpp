#include "BulletRewardUpdate.hpp"

extern "C" int __stdcall BulletRewardUpdateProbe(BulletRewardManagerView *manager,
    const BulletVectorView *position, int color)
{
    SpawnBulletReward(position, color);
    return UpdateBulletRewards(manager);
}
