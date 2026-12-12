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

inline NumericPopupOwner::NumericPopupOwner()
{
    memset(this, 0, sizeof(*this));
    flags |= 2;
    g_NumericPopupOwner = this;
}

NumericPopupOwner::~NumericPopupOwner()
{
    RemovePopupTask(tickTask);
    RemovePopupTask(drawTask);
    g_NumericPopupOwner = 0;
}

NumericPopupOwner *CreateNumericPopup()
{
    NumericPopupOwner *owner = new NumericPopupOwner;
    if (InitializeNumericPopup(owner))
    {
        delete owner;
        return 0;
    }
    return owner;
}

void DeleteNumericPopup()
{
    if (g_NumericPopupOwner)
        delete g_NumericPopupOwner;
}
