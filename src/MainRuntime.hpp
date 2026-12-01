#pragma once
#include <Windows.h>
#include <stddef.h>

// Partial physical view rooted at TH125 0x004D0CD0. Unknown storage is retained
// between independently observed fields; the complete owner size is open.
struct MainRuntimeView
{
    HINSTANCE instance;
    void *d3dInterface;
    void *d3dDevice;
    unsigned char unknown00c[0x584];
    unsigned int flags;
    unsigned char unknown594[0x268];
    int sceneAssetExitRequested, sceneAssetWorkerActive;
    unsigned char unknown804[0xc];
    CRITICAL_SECTION criticalSections[12];
    unsigned char criticalDepth[12];
};

typedef char MainRuntimeFlagsOffset[(offsetof(MainRuntimeView, flags) == 0x590) ? 1 : -1];
typedef char MainRuntimeSceneExitOffset[(offsetof(MainRuntimeView, sceneAssetExitRequested) == 0x7fc) ? 1 : -1];
typedef char MainRuntimeSceneActiveOffset[(offsetof(MainRuntimeView, sceneAssetWorkerActive) == 0x800) ? 1 : -1];
typedef char MainRuntimeCriticalOffset[(offsetof(MainRuntimeView, criticalSections) == 0x810) ? 1 : -1];
typedef char MainRuntimeDepthOffset[(offsetof(MainRuntimeView, criticalDepth) == 0x930) ? 1 : -1];
typedef char MainRuntimeViewSize[(sizeof(MainRuntimeView) == 0x93c) ? 1 : -1];

extern MainRuntimeView g_MainRuntime;
