#include "CallbackTaskRuntime.hpp"
#include "CallbackTaskCreation.hpp"
#include <new>

extern "C" int __stdcall CallbackTaskLifetimeProbe(CallbackTaskRuntimeView *manager,
    CallbackTaskView *task, TaskCallback callback, void *context, int priority)
{
    new (manager) CallbackTaskRuntimeView;
    CreateActiveTickTask(callback, context, priority);
    CreateActiveDrawTask(callback, context, priority);
    CreateInactiveTickTask(callback, context, priority);
    CreateInactiveDrawTask(callback, context, priority);
    manager->RemoveTaskLocked(task);
    manager->Shutdown();
    return DispatchDrawTasks();
}
