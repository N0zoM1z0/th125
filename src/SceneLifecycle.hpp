#pragma once
#include "StageTimer.hpp"
#include "MainMenuTick.hpp"

struct SceneLifecycleView
{
    unsigned char unknown000[0x10];
    StageTimerView time;
    unsigned char unknown024[0x60 - 0x24];
    unsigned int flags;
    unsigned char unknown064[0x74 - 0x64];
    int mode74;
};

struct SceneLoadingView
{
    unsigned char unknown000[0x20];
    int age;
};

struct SceneReplayView
{
    unsigned char unknown000[0x3614];
    unsigned int flags;
};

struct SceneSelectionView
{
    int id;
    unsigned char unknown004[0x24 - 4];
    int value24;
};

struct SceneAnimationOwnerView
{
    unsigned char unknown000[0x1c840];
    int animationId0, animationId1;
};

struct SceneRefreshView
{
    unsigned char unknown000[0x2614];
    int suppressed;
};

extern SceneLifecycleView *g_SceneController;
extern SceneLoadingView *g_SceneLoading;
extern SceneReplayView *g_SceneReplay;
extern SceneSelectionView *g_SceneSelection;
extern SceneAnimationOwnerView *g_SceneAnimationOwner;
extern SceneRefreshView *g_SceneRefresh;
extern MenuTaskOwnerView *g_SceneTaskOwner4B68C0, *g_SceneTaskOwner4B68A4;
extern MenuTaskOwnerView *g_SceneTaskOwner4B6788, *g_SceneTaskOwner4B68D8, *g_SceneTaskOwner4B6780;
extern int g_SceneStatus;
extern const char g_SceneAppearScript[];

int __stdcall TickSceneLifecycle(SceneLifecycleView *scene);
typedef char SceneLifecycleTimerOffset[(offsetof(SceneLifecycleView, time) == 0x10) ? 1 : -1];
typedef char SceneLifecycleFlagsOffset[(offsetof(SceneLifecycleView, flags) == 0x60) ? 1 : -1];
typedef char SceneLifecycleSize[(sizeof(SceneLifecycleView) == 0x78) ? 1 : -1];
