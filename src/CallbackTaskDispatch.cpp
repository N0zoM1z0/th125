#include "CallbackTaskRuntime.hpp"
#include "MainRuntime.hpp"

static __forceinline void EnterTaskLock()
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[0]);
        ++g_MainRuntime.criticalDepth[0];
    }
}

static __forceinline void LeaveTaskLock()
{
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);
        --g_MainRuntime.criticalDepth[0];
    }
}

int __stdcall DispatchTickTasks(CallbackTaskRuntimeView *manager)
{
    EnterTaskLock();
restart:
    int count = 0;
    for (CallbackTaskLinkView *node = manager->lists.tick.link.next;
        node; node = manager->next)
    {
        manager->next = node->next;
        CallbackTaskView *task = node->task;
        if (!task->callback) continue;
        if (!(task->flags.value & 2)) goto counted;
retry:
        if (manager->paused) goto removing;
        LeaveTaskLock();
        int result = task->callback(task->context);
        EnterTaskLock();
        switch (result)
        {
        case 0: manager->RemoveTask(task); break;
        case 2: if (task->flags.value & 2) goto retry; break;
        case 4: case 8: count = 0; goto done;
        case 3: count = 1; goto done;
        case 5: count = -1; goto done;
        case 6: goto restart;
        case 7:
removing:
            if (task->remove) task->remove(task->context);
            break;
        }
counted:
        ++count;
    }
done:
    LeaveTaskLock();
    return count;
}

int DispatchDrawTasks()
{
    CallbackTaskRuntimeView *manager =
        reinterpret_cast<CallbackTaskRuntimeView *>(g_CallbackTaskManager);
    EnterTaskLock();
    int count = 0;
    for (CallbackTaskLinkView *node = manager->lists.draw.link.next;
        node; node = manager->next)
    {
        manager->next = node->next;
        CallbackTaskView *task = node->task;
        if (!task->callback) continue;
        if (!(task->flags.value & 2)) goto counted;
retry:
        LeaveTaskLock();
        int result = task->callback(task->context);
        EnterTaskLock();
        switch (result)
        {
        case 0: manager->RemoveTask(task); break;
        case 2: if (task->flags.value & 2) goto retry; break;
        case 4: count = 0; goto done;
        case 3: count = 1; goto done;
        case 5: count = -1; goto done;
        }
counted:
        ++count;
    }
done:
    LeaveTaskLock();
    return count;
}
