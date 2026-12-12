#include "CallbackTaskRuntime.hpp"
#include "MainRuntime.hpp"
#include "RuntimeThread.hpp"

CallbackTaskRuntimeView::~CallbackTaskRuntimeView()
{
    Shutdown();
}

void __stdcall ClearCallbackTasks(CallbackTaskRuntimeView *manager, CallbackTaskView *root)
{
    CallbackTaskLinkView *next;
    for (CallbackTaskLinkView *node = root->link.next; node; node = next)
    {
        CallbackTaskView *task = node->task;
        next = node->next;
        if (task)
        {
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
}

void CallbackTaskRuntimeView::RemoveTaskLocked(CallbackTaskView *task)
{
    if (!task) return;
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[0]);
        ++g_MainRuntime.criticalDepth[0];
    }
    RemoveTask(task);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);
        --g_MainRuntime.criticalDepth[0];
    }
}

void CallbackTaskRuntimeView::Shutdown()
{
    reinterpret_cast<RuntimeThreadView *>(reinterpret_cast<unsigned char *>(
        &g_MainRuntime) + 0x7f0)->Stop();
    paused = 1;
    DispatchTickTasks(this);
    ClearCallbackTasks(this, &lists.tick);
    ClearCallbackTasks(this, &lists.draw);
}
