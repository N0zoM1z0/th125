#include "CallbackTaskCreation.hpp"

CallbackTaskView *__stdcall CreateCallbackTask(TaskCallback callback)
{
    CallbackTaskView *task = new CallbackTaskView;
    task->flags.value |= 1;
    task->callback = callback;
    task->initialize = 0;
    task->remove = 0;
    return task;
}

CallbackTaskView *__stdcall CreateActiveTickTask(TaskCallback callback, void *context, int priority)
{
    CallbackTaskView *task = CreateCallbackTask(callback);
    task->flags.value |= 2;
    task->context = context;
    RegisterTickTask(task, priority);
    return task;
}

CallbackTaskView *__stdcall CreateActiveDrawTask(TaskCallback callback, void *context, int priority)
{
    CallbackTaskView *task = CreateCallbackTask(callback);
    task->flags.value |= 2;
    task->context = context;
    RegisterDrawTask(task, priority);
    return task;
}

CallbackTaskView *__stdcall CreateInactiveTickTask(TaskCallback callback, void *context, int priority)
{
    CallbackTaskView *task = CreateCallbackTask(callback);
    task->flags.value &= ~2u;
    task->context = context;
    RegisterTickTask(task, priority);
    return task;
}

CallbackTaskView *__stdcall CreateInactiveDrawTask(TaskCallback callback, void *context, int priority)
{
    CallbackTaskView *task = CreateCallbackTask(callback);
    task->flags.value &= ~2u;
    task->context = context;
    RegisterDrawTask(task, priority);
    return task;
}
