#include "SceneCompletionRecordOwnership.hpp"
#include "CallbackTaskRuntime.hpp"
#include "MainRuntime.hpp"
#include <new>

namespace
{
__forceinline void RemoveRecordTask(CallbackTaskView *task)
{
    if (!task) return;
    CallbackTaskRuntimeView *manager = reinterpret_cast<CallbackTaskRuntimeView *>(g_CallbackTaskManager);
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

SceneCompletionOwnedRecords::~SceneCompletionOwnedRecords()
{
    ::operator delete(recordHeader);
    for (int i = 0; i < 140; ++i)
        ClearScene(i);
    ::operator delete(recordBuffer);
    recordBuffer = 0;
    for (int i = 0; i < 140; ++i)
    {
        ::operator delete(live[i]);
        live[i] = 0;
    }
    RemoveRecordTask(tickTask);
    RemoveRecordTask(extraTask);
    RemoveRecordTask(drawTask);
    if (reinterpret_cast<SceneCompletionRecordTables *>(this) == g_SceneCompletionRecords)
        g_SceneCompletionRecords = 0;
}
