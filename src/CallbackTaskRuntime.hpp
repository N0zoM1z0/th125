#pragma once
#include "CallbackTask.hpp"

struct CallbackTaskRuntimeView
{
    CallbackTaskManagerView lists;
    CallbackTaskLinkView *next;
    int paused;

    CallbackTaskRuntimeView();
    void RemoveTask(CallbackTaskView *task);
    void RemoveTaskLocked(CallbackTaskView *task);
    void Shutdown();
};

void __stdcall ClearCallbackTasks(CallbackTaskView *root, CallbackTaskRuntimeView *manager);
int __stdcall DispatchTickTasks(CallbackTaskRuntimeView *manager);
int DispatchDrawTasks();

typedef char CallbackTaskNextOffset[(offsetof(CallbackTaskRuntimeView, next) == 0x48) ? 1 : -1];
typedef char CallbackTaskPausedOffset[(offsetof(CallbackTaskRuntimeView, paused) == 0x4c) ? 1 : -1];
