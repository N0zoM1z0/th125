#include "SceneLifecycle.hpp"
#include "PlayerResources.hpp"
#include "MainRuntime.hpp"
#include "RuntimeThread.hpp"
#include "AnimationRuntime.hpp"
#include "StageTween.hpp"
#include <string.h>

const char g_SceneAppearScript[] = "Appear";

// These dependencies retain observed, ordinary caller-facing interfaces.
void __stdcall DestroySceneLoadingContents(SceneLoadingView *loading);
void __stdcall DestroySceneReplayContents(SceneReplayView *replay);
double ReadSceneClock();
void PrepareSceneInput41E2D0();
void PrepareSceneReplay406190();
void PrepareSceneReplay406290();
void PrepareSceneReplay406330();
void ResetMenuSystem407550();
void ResetMenuSystem40D370();
void __stdcall ResetMainMenuFile40D410(MainMenuFileView *file);
void ResetSceneSystem41D050();
void ResetSceneSystem43C8B0();
void __stdcall StartMainMenuScript(const void *script, const MainMenuSpawnView *parameters);
void ResetMenuSystem41B2E0();
void PrepareMainMenuAction40D4E0();
void ResetSceneSystem430880();
void StopSceneAudio();
void __stdcall ConfigureSceneAudio(int flag, int value);
void __stdcall StartSceneMessage(int kind, int duration, int value0, int value1, int value2);
void __stdcall ChangeMainMenuState(MainRuntimeView *runtime, int state);
void __stdcall RefreshSceneState(GameStateView *state);

struct SceneRuntimeModeView
{
    unsigned char unknown000[0x558];
    int nextScene;
    unsigned char unknown55c[8];
    int mode;
};

struct SceneExtendedTaskOwnerView
{
    unsigned char unknown000[0x3dec0];
    CallbackTaskView *tickTask, *drawTask;
};

static inline void EnableOptionalTasks(MenuTaskOwnerView *owner)
{
    if (owner->tickTask) owner->tickTask->flags.value |= 2;
    if (owner->drawTask) owner->drawTask->flags.value |= 2;
}

static inline void EnableTasks(MenuTaskOwnerView *owner)
{
    owner->tickTask->flags.value |= 2;
    owner->drawTask->flags.value |= 2;
}

int __stdcall TickSceneLifecycle(SceneLifecycleView *scene)
{
    RuntimeThreadView *worker = reinterpret_cast<RuntimeThreadView *>(
        reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x7f0);
    SceneRuntimeModeView *runtime = reinterpret_cast<SceneRuntimeModeView *>(&g_MainRuntime);
    SceneLoadingView *loading = g_SceneLoading;
    if (loading && loading->age >= 60)
    {
        worker->Stop();
        if (loading)
        {
            DestroySceneLoadingContents(loading);
            operator delete(loading);
        }
    }
    if (!scene->time.current)
    {
        if (!g_CurrentScene->mode74) g_GameState.sceneStartTime = ReadSceneClock();
        if (scene->flags & 8)
        {
            worker->Stop();
            runtime->nextScene = ((~(g_MainRuntime.flags >> 13)) & 1) | 2;
            return 1;
        }
        PrepareSceneInput41E2D0();
        PrepareSceneReplay406190();
        if (g_SceneReplay)
        {
            PrepareSceneReplay406290();
            PrepareSceneReplay406330();
            scene->flags |= 0x800;
        }
        else
        {
            scene->flags &= ~0x800u;
            ResetMenuSystem407550();
            ResetPlayerState(g_PlayerSystem);
            ResetMenuSystem40D370();
            ResetMainMenuFile40D410(g_MainMenuFile);
            ResetSceneSystem41D050();
            g_GameState.sceneFrames = g_GameState.totalFrames = 0;
            ResetSceneSystem43C8B0();
            MainMenuSpawnView parameters;
            memset(&parameters, 0, sizeof(parameters));
            StartMainMenuScript(g_SceneAppearScript, &parameters);
            ResetMenuSystem41B2E0();
            EnableOptionalTasks(g_SceneTaskOwner4B68C0);
            PrepareMainMenuAction40D4E0();
            EnableOptionalTasks(g_MenuTaskOwner4B677C);
            EnableOptionalTasks(reinterpret_cast<MenuTaskOwnerView *>(g_MainMenuFile));
            SceneExtendedTaskOwnerView *extended = reinterpret_cast<SceneExtendedTaskOwnerView *>(g_MenuTaskOwner4B68A0);
            extended->tickTask->flags.value |= 2;
            extended->drawTask->flags.value |= 2;
            EnableOptionalTasks(g_SceneTaskOwner4B68A4);
            EnableTasks(g_SceneTaskOwner4B6788);
            EnableTasks(g_SceneTaskOwner4B68D8);
            EnableOptionalTasks(g_SceneTaskOwner4B6780);
            ResetSceneSystem430880();
            if (g_SceneSelection->id == 0x82) ConfigureSceneAudio(1, 1);
            else if (!(g_GameState.flags & 0x20) && runtime->mode)
                ConfigureSceneAudio(0, g_SceneSelection->value24);
            SetAnimationInterrupt(g_SceneAnimationOwner->animationId0, 1);
            int *animationId = &g_SceneAnimationOwner->animationId1;
            SetAnimationInterrupt(*animationId, 1);
            *animationId = 0;
        }
    }
    else if (scene->time.current == 30 && (scene->flags & 0x800))
    {
        scene->flags &= ~0x800u;
        ResetMenuSystem407550();
        ResetPlayerState(g_PlayerSystem);
        ResetMenuSystem40D370();
        ResetMainMenuFile40D410(g_MainMenuFile);
        ResetSceneSystem41D050();
        g_GameState.sceneFrames = g_GameState.totalFrames = 0;
        ResetSceneSystem43C8B0();
        MainMenuSpawnView parameters;
        memset(&parameters, 0, sizeof(parameters));
        StartMainMenuScript(g_SceneAppearScript, &parameters);
        ResetMenuSystem41B2E0();
        EnableOptionalTasks(g_SceneTaskOwner4B68C0);
        PrepareMainMenuAction40D4E0();
        EnableOptionalTasks(g_MenuTaskOwner4B677C);
        EnableOptionalTasks(reinterpret_cast<MenuTaskOwnerView *>(g_MainMenuFile));
        SceneExtendedTaskOwnerView *extended = reinterpret_cast<SceneExtendedTaskOwnerView *>(g_MenuTaskOwner4B68A0);
        extended->tickTask->flags.value |= 2;
        extended->drawTask->flags.value |= 2;
        EnableOptionalTasks(g_SceneTaskOwner4B68A4);
        EnableTasks(g_SceneTaskOwner4B6788);
        EnableTasks(g_SceneTaskOwner4B68D8);
        EnableOptionalTasks(g_SceneTaskOwner4B6780);
        ResetSceneSystem430880();
        StopSceneAudio();
        ConfigureSceneAudio(0, g_SceneSelection->value24);
        int *animationId = &g_SceneAnimationOwner->animationId1;
        SetAnimationInterrupt(*animationId, 1);
        *animationId = 0;
        SetStageTimer(&scene->time, 0);
    }
    if (scene->time.current == 5) g_SceneStatus = 2;
    SceneReplayView *replay = g_SceneReplay;
    if (replay && (replay->flags & 8))
    {
        if (replay)
        {
            DestroySceneReplayContents(replay);
            operator delete(replay);
        }
    }
    if (scene->flags & 4)
    {
        scene->flags |= 0x80;
        return 1;
    }
    if ((g_GameState.flags & 0x20) && scene->time.current >= 70)
    {
        if ((g_MainMenuInput.current & 0x8080003) || (scene->flags & 0x70))
            runtime->nextScene = (g_MainRuntime.flags & 0x2000) ? 2 : 4;
        if (scene->time.current == 3540) StartSceneMessage(5, 60, 0, 0, 49);
        else if (scene->time.current == 3600) ChangeMainMenuState(&g_MainRuntime, 4);
    }
    if (scene->flags & 0x70) return 3;
    if (!g_SceneRefresh->suppressed) RefreshSceneState(&g_GameState);
    AdvanceStageTimer(&scene->time);
    return 1;
}
