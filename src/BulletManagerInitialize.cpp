#include "BulletManagerOwnership.hpp"
#include "AnimationDocumentLifetime.hpp"
#include "ErrorLog.hpp"
#include "AnimationDocumentMarks.hpp"
#include <string.h>

extern const char g_LaserAnimationFile[], g_LaserAnimationLoadError[];

namespace
{
__forceinline CallbackTaskView *MakeBulletManagerTask(OwnedBulletManager *self, TaskCallback callback)
{
    CallbackTaskView *task = new CallbackTaskView;
    task->callback = callback;
    task->initialize = 0;
    task->remove = 0;
    task->context = self;
    task->flags.value = (task->flags.value & ~2u) | 1u;
    return task;
}
}

int __stdcall InitializeBulletManager(OwnedBulletManager *self)
{
    self->document = LoadAnimationDocumentSlot(6, g_LaserAnimationFile);
    if (!self->document)
    {
        AppendLog(&g_RuntimeLog.buffer, g_LaserAnimationLoadError);
        return -1;
    }
    BulletManagerTransformView *manager = reinterpret_cast<BulletManagerTransformView *>(self);
    self->bulletCursor = manager->bullets;
    manager->bullets[2000].state = 6;
    CallbackTaskView *task = MakeBulletManagerTask(self, BulletManagerTickCallback);
    RegisterTickTask(task, 23);
    self->tickTask = task;
    task = MakeBulletManagerTask(self, BulletManagerDrawCallback);
    RegisterDrawTask(task, 31);
    self->drawTask = task;
    return 0;
}

void ResetBulletManager()
{
    AnimationVmRemovalManagerView *animations = reinterpret_cast<AnimationVmRemovalManagerView *>(g_AnimationManager);
    BulletManagerTransformView *manager = g_BulletManager;
    MarkDocumentVms(animations, manager->document);
    memset(manager->bullets, 0, sizeof(manager->bullets));
    manager->bulletCursor = manager->bullets;
    manager->bullets[2000].state = 6;
}
