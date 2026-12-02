#pragma once
#include "BulletReward.hpp"

// Owning counterpart of the gameplay view. Keep construction policy local:
// existing gameplay views describe storage without constructing it.
struct OwnedBulletReward : BulletRewardView
{
    OwnedBulletReward();
};

struct OwnedBulletRewardManager
{
    unsigned int flags;
    unsigned char unknown004[0x10];
    OwnedBulletReward items[200];
    int cursor, count;
    float chargeScale;
    CallbackTaskView *tickTask, *drawTask;

    OwnedBulletRewardManager();
    ~OwnedBulletRewardManager();
};
typedef char OwnedBulletRewardSize[(sizeof(OwnedBulletReward) == sizeof(BulletRewardView)) ? 1 : -1];
typedef char OwnedBulletRewardManagerSize[(sizeof(OwnedBulletRewardManager) == sizeof(BulletRewardManagerView)) ? 1 : -1];
typedef char OwnedBulletRewardItemsOffset[(offsetof(OwnedBulletRewardManager, items) == 0x14) ? 1 : -1];
int __stdcall InitializeBulletRewardManager(OwnedBulletRewardManager *manager);
OwnedBulletRewardManager *CreateBulletRewardManager();
void DeleteBulletRewardManager();
