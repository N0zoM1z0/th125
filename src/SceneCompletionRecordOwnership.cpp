#include "SceneCompletionRecordOwnership.hpp"
#include "CallbackTaskRuntime.hpp"
#include "MainRuntime.hpp"
#include <new>
#include <string.h>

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
    delete recordHeader;
    for (int i = 0; i < 140; ++i)
        ClearScene(i);
    delete recordBuffer;
    recordBuffer = 0;
    for (int i = 0; i < 140; ++i)
    {
        delete live[i];
        live[i] = 0;
    }
    RemoveRecordTask(tickTask);
    RemoveRecordTask(extraTask);
    RemoveRecordTask(drawTask);
    if (reinterpret_cast<SceneCompletionRecordTables *>(this) == g_SceneCompletionRecords)
        g_SceneCompletionRecords = 0;
}


inline SceneCompletionOwnedRecords::SceneCompletionOwnedRecords()
{
    memset(this, 0, sizeof(*this));
}

// The second parameter refers to the static replay/session context; its
// nominal layout has not yet been recovered.
struct SceneRecordSessionContext;
extern SceneRecordSessionContext g_SceneRecordSessionContext;
int __stdcall InitializeSceneCompletionRecords(SceneCompletionOwnedRecords *records,
    int mode, SceneRecordSessionContext *context);

SceneCompletionOwnedRecords *__stdcall CreateSceneCompletionRecords(int mode)
{
    SceneCompletionOwnedRecords *records = new SceneCompletionOwnedRecords;
    if (InitializeSceneCompletionRecords(records, mode, &g_SceneRecordSessionContext))
    {
        delete records;
        return 0;
    }
    return records;
}
