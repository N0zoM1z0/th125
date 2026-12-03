#include "LaserManagerLifecycle.hpp"
#include "CallbackTaskRuntime.hpp"
#include "MainRuntime.hpp"
#include <new>
#include <string.h>

namespace
{
struct LaserReleaseVtableView
{
    void *other[4];
    void (__thiscall *release)(LaserDataCaptureView *);
};

static __forceinline void RemoveLaserTask(CallbackTaskView *task)
{
    CallbackTaskRuntimeView *manager =
        reinterpret_cast<CallbackTaskRuntimeView *>(g_CallbackTaskManager);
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

inline PlayerCameraLaserScoreView::PlayerCameraLaserScoreView()
{
    memset(this, 0, sizeof(*this));
    nextId = 0x10000;
    g_PlayerCameraLaserScore = this;
}

PlayerCameraLaserScoreView::~PlayerCameraLaserScoreView()
{
    RemoveLaserTask(tickTask);
    RemoveLaserTask(drawTask);
    for (LaserDataCaptureView *laser = sentinel.next; laser; )
    {
        LaserDataCaptureView *next = laser->next;
        reinterpret_cast<const LaserReleaseVtableView *>(laser->vtable)->release(laser);
        laser->previous->next = laser->next;
        if (laser->next) laser->next->previous = laser->previous;
        ::operator delete(laser);
        laser = next;
    }
    g_PlayerCameraLaserScore = 0;
}

PlayerCameraLaserScoreView *CreateLaserManager()
{
    PlayerCameraLaserScoreView *manager = new PlayerCameraLaserScoreView;
    if (InitializeLaserManager(manager))
    {
        delete manager;
        return 0;
    }
    return manager;
}
