#include "LaserManagerLifecycle.hpp"
#include "AnimationDocumentLifetime.hpp"
#include "ErrorLog.hpp"

extern const char g_LaserAnimationFile[], g_LaserAnimationLoadError[];
int __fastcall LaserManagerTickCallback(void *context);
int __fastcall LaserManagerDrawCallback(void *context);

static __forceinline CallbackTaskView *CreateLaserTask(PlayerCameraLaserScoreView *manager,
    TaskCallback callback)
{
    CallbackTaskView *task = new CallbackTaskView;
    task->callback = callback;
    task->initialize = 0;
    task->remove = 0;
    task->context = manager;
    task->flags.value = (task->flags.value & ~2u) | 1;
    return task;
}

int __stdcall InitializeLaserManager(PlayerCameraLaserScoreView *manager)
{
    AnimationDocumentView *&document = manager->document;
    document = LoadAnimationDocumentSlot(6, g_LaserAnimationFile);
    if (!document)
    {
        AppendLog(&g_RuntimeLog.buffer, g_LaserAnimationLoadError);
        return -1;
    }
    CallbackTaskView *task = CreateLaserTask(manager, LaserManagerTickCallback);
    RegisterTickTask(task, 0x16);
    manager->tickTask = task;
    task = CreateLaserTask(manager, LaserManagerDrawCallback);
    RegisterDrawTask(task, 0x1d);
    manager->drawTask = task;
    manager->tail = &manager->sentinel;
    return 0;
}
