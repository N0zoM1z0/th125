#include "RuntimeFrameTimingLifecycle.hpp"
#include "CallbackTaskRuntime.hpp"
#include "MainRuntime.hpp"
#include <string.h>

namespace
{
struct FrameTimingTaskPrefix
{
    unsigned int flags;
    unsigned char unknown004[8];
    CallbackTaskView *drawTask;
};
typedef char FrameTimingTaskOffset[(offsetof(FrameTimingTaskPrefix, drawTask) == 0xc) ? 1 : -1];
}

inline RuntimeFrameTimingOwner::RuntimeFrameTimingOwner()
{
    memset(this, 0, sizeof(*this));
    reinterpret_cast<FrameTimingTaskPrefix *>(this)->flags |= 2;
    g_RuntimeFrameTiming = this;
}

RuntimeFrameTimingOwner::~RuntimeFrameTimingOwner()
{
    CallbackTaskView *task = reinterpret_cast<FrameTimingTaskPrefix *>(this)->drawTask;
    CallbackTaskRuntimeView *manager =
        reinterpret_cast<CallbackTaskRuntimeView *>(g_CallbackTaskManager);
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
    g_RuntimeFrameTiming = 0;
}

RuntimeFrameTimingOwner *CreateRuntimeFrameTiming()
{
    RuntimeFrameTimingOwner *time = new RuntimeFrameTimingOwner;
    if (RegisterRuntimeFrameTiming(time))
    {
        delete time;
        return 0;
    }
    return time;
}

void ReleaseRuntimeFrameTiming()
{
    RuntimeFrameTimingOwner *time = static_cast<RuntimeFrameTimingOwner *>(g_RuntimeFrameTiming);
    if (time) delete time;
}
