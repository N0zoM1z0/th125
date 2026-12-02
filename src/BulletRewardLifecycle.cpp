#include "BulletRewardLifecycle.hpp"
#include "BulletRewardDraw.hpp"
#include "CallbackTaskRuntime.hpp"
#include <string.h>

OwnedBulletReward::OwnedBulletReward()
{
    time.flags &= ~1u;
}

OwnedBulletRewardManager::OwnedBulletRewardManager()
{
    memset(this, 0, sizeof(*this));
    flags |= 2;
    g_BulletRewardManager = reinterpret_cast<BulletRewardManagerView *>(this);
}

OwnedBulletRewardManager::~OwnedBulletRewardManager()
{
    reinterpret_cast<CallbackTaskRuntimeView *>(g_CallbackTaskManager)->RemoveTaskLocked(tickTask);
    reinterpret_cast<CallbackTaskRuntimeView *>(g_CallbackTaskManager)->RemoveTaskLocked(drawTask);
    g_BulletRewardManager = 0;
}

int __stdcall InitializeBulletRewardManager(OwnedBulletRewardManager *manager)
{
    CallbackTaskView *task = new CallbackTaskView;
    task->callback = BulletRewardTickCallback;
    task->initialize = 0;
    task->remove = 0;
    task->context = manager;
    task->flags.value = (task->flags.value & ~2u) | 1;
    RegisterTickTask(task, 0x18);
    manager->tickTask = task;
    task = new CallbackTaskView;
    task->callback = BulletRewardDrawCallback;
    task->initialize = 0;
    task->remove = 0;
    task->context = manager;
    task->flags.value = (task->flags.value & ~2u) | 1;
    RegisterDrawTask(task, 0x1b);
    manager->drawTask = task;
    manager->count = 0;
    manager->chargeScale = 1.0f;
    return 0;
}

OwnedBulletRewardManager *CreateBulletRewardManager()
{
    OwnedBulletRewardManager *manager = new OwnedBulletRewardManager;
    if (InitializeBulletRewardManager(manager))
    {
        delete manager;
        return 0;
    }
    return manager;
}

void DeleteBulletRewardManager()
{
    if (g_BulletRewardManager)
        delete reinterpret_cast<OwnedBulletRewardManager *>(g_BulletRewardManager);
}
