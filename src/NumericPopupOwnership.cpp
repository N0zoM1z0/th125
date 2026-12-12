#include "NumericPopupOwnership.hpp"
#include "CallbackTaskRuntime.hpp"
#include "MainRuntime.hpp"
#include <string.h>

namespace
{
__forceinline void RemovePopupTask(CallbackTaskView *task)
{
    CallbackTaskRuntimeView *manager = reinterpret_cast<CallbackTaskRuntimeView *>(g_CallbackTaskManager);
    if (!task) return;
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

NumericPopupOwner::~NumericPopupOwner()
{
    RemovePopupTask(tickTask);
    RemovePopupTask(drawTask);
    g_NumericPopupOwner = 0;
}

void DeleteNumericPopup()
{
    NumericPopupOwner *owner = g_NumericPopupOwner;
    if (owner)
        delete owner;
}
