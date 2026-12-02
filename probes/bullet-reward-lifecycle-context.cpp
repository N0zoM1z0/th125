#include "BulletRewardLifecycle.hpp"

extern "C" int (__stdcall *g_RewardInitialize)(OwnedBulletRewardManager *) = InitializeBulletRewardManager;
extern "C" OwnedBulletRewardManager *__stdcall BulletRewardLifecycleProbe(CallbackTaskView *task, int priority)
{
    RegisterTickTask(task, priority);
    RegisterDrawTask(task, priority);
    DeleteBulletRewardManager();
    return CreateBulletRewardManager();
}
