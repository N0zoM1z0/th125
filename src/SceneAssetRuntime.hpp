#pragma once
#include "RuntimeCritical.hpp"

void __stdcall EnterRuntimeCriticalSection(MainRuntimeView *self, int index);

inline void EnterSceneAssetQueueCritical()
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[4]);
        ++g_MainRuntime.criticalDepth[4];
    }
}

inline void LeaveSceneAssetQueueCritical()
{
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[4]);
        --g_MainRuntime.criticalDepth[4];
    }
}

inline int &SceneAssetExitRequested()
{
    return g_MainRuntime.sceneAssetExitRequested;
}

inline int &SceneAssetWorkerActive()
{
    return g_MainRuntime.sceneAssetWorkerActive;
}

inline void FinishSceneAssetWorker()
{
    *reinterpret_cast<volatile int *>(&g_MainRuntime.sceneAssetExitRequested) = 1;
    *reinterpret_cast<volatile int *>(&g_MainRuntime.sceneAssetWorkerActive) = 0;
}
