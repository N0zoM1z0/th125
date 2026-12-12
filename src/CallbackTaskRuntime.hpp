#pragma once
#include "CallbackTask.hpp"

struct CallbackTaskRuntimeView
{
    CallbackTaskManagerView lists;
    CallbackTaskLinkView *next;
    int paused;

    CallbackTaskRuntimeView() : paused(0) {}
    ~CallbackTaskRuntimeView();
    // The shared unlink routine takes the manager in ECX and the task in EDX.
    void __fastcall RemoveTask(CallbackTaskView *task);
    void RemoveTaskLocked(CallbackTaskView *task);
    void Shutdown();
};

void __stdcall ClearCallbackTasks(CallbackTaskRuntimeView *manager, CallbackTaskView *root);
int __stdcall DispatchTickTasks(CallbackTaskRuntimeView *manager);
int DispatchDrawTasks();

typedef char CallbackTaskNextOffset[(offsetof(CallbackTaskRuntimeView, next) == 0x48) ? 1 : -1];
typedef char CallbackTaskPausedOffset[(offsetof(CallbackTaskRuntimeView, paused) == 0x4c) ? 1 : -1];
