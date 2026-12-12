#include "BulletManagerOwnership.hpp"
#include "AnimationDocumentMarks.hpp"
#include "CallbackTaskRuntime.hpp"
#include "MainRuntime.hpp"
#include <string.h>

namespace
{
__forceinline void RemoveBulletManagerTask(CallbackTaskView *task)
{
    CallbackTaskRuntimeView *manager = reinterpret_cast<CallbackTaskRuntimeView *>(g_CallbackTaskManager);
    if (!task) return;
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[0]);
        ++g_MainRuntime.criticalDepth[0];
    }
    manager->RemoveTask(task);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);
        --g_MainRuntime.criticalDepth[0];
    }
}
}

inline OwnedBulletManager::OwnedBulletManager()
{
    memset(this, 0, sizeof(*this));
    g_BulletManager = reinterpret_cast<BulletManagerTransformView *>(this);
}

OwnedBulletManager::~OwnedBulletManager()
{
    RemoveBulletManagerTask(tickTask);
    RemoveBulletManagerTask(drawTask);
    MarkDocumentVms(reinterpret_cast<AnimationVmRemovalManagerView *>(g_AnimationManager), document);
    g_BulletManager = 0;
}

OwnedBulletManager *CreateBulletManager()
{
    OwnedBulletManager *self = new OwnedBulletManager;
    if (InitializeBulletManager(self))
    {
        delete self;
        return 0;
    }
    return self;
}

void DeleteBulletManager()
{
    OwnedBulletManager *self = reinterpret_cast<OwnedBulletManager *>(g_BulletManager);
    if (self) delete self;
}
