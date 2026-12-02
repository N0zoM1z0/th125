#include "BulletRewardDraw.hpp"

extern "C" TaskCallback g_BulletRewardCallbacks[2] = {
    BulletRewardTickCallback, BulletRewardDrawCallback
};

extern "C" int __stdcall BulletRewardDrawProbe(BulletRewardManagerView *manager, int callback)
{
    int result = DrawBulletRewards(manager);
    return result + g_BulletRewardCallbacks[callback & 1](manager);
}
