#include "CallbackTask.hpp"
#include "MainRuntime.hpp"

int __stdcall RegisterTickTask(CallbackTaskView *task, int priority)
{
    CallbackTaskManagerView *manager = g_CallbackTaskManager;
    int result = 0;
    if (task->initialize)
    {
        result = task->initialize(task->context);
        task->initialize = 0;
    }
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[0]);
        ++g_MainRuntime.criticalDepth[0];
    }
    CallbackTaskLinkView *node = &manager->tick.link;
    task->priority = priority;
    while (node->next && node->next->task->priority < priority) node = node->next;
    node->InsertAfter(&task->link);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);
        --g_MainRuntime.criticalDepth[0];
    }
    return result;
}

int __stdcall RegisterDrawTask(CallbackTaskView *task, int priority)
{
    CallbackTaskManagerView *manager = g_CallbackTaskManager;
    int result = 0;
    if (task->initialize)
    {
        result = task->initialize(task->context);
        task->initialize = 0;
    }
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[0]);
        ++g_MainRuntime.criticalDepth[0];
    }
    CallbackTaskLinkView *node = &manager->draw.link;
    task->priority = priority;
    while (node->next && node->next->task->priority < priority) node = node->next;
    node->InsertAfter(&task->link);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);
        --g_MainRuntime.criticalDepth[0];
    }
    return result;
}
