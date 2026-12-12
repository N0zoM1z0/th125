#include "RuntimeFront.hpp"
#include <process.h>

namespace
{
__forceinline CallbackTaskView *CreateFrontTask(RuntimeFrontView *front, TaskCallback callback)
{
    CallbackTaskView *task = new CallbackTaskView;
    task->callback = callback;
    task->initialize = 0;
    task->remove = 0;
    task->context = front;
    task->flags.value = (task->flags.value & ~2u) | 1;
    return task;
}
}

int __stdcall InitializeRuntimeFront(RuntimeFrontView *front)
{
    CallbackTaskView *task = CreateFrontTask(front, RuntimeFrontTickCallback);
    RegisterTickTask(task, 3);
    front->tickTask = task;
    task = CreateFrontTask(front, RuntimeFrontDrawCallback);
    RegisterDrawTask(task, 58);
    front->drawTask = task;

    RuntimeThreadView *thread = &front->loader;
    thread->Stop();
    thread->procedure = reinterpret_cast<RuntimeThreadProcedure>(LoadRuntimeFrontResources);
    thread->active = 1;
    thread->exitRequested = 0;
    thread->handle = reinterpret_cast<HANDLE>(_beginthreadex(0, 0,
        thread->procedure, front, 0, &thread->threadId));
    return 0;
}
