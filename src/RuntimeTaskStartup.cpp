#include "AnimationCreation.hpp"
#include "BulletSoundQueue.hpp"
#include "CallbackTask.hpp"
#include "RuntimeCamera.hpp"
#include "RuntimeDrawTasks.hpp"
#include "RuntimeFrameTimingLifecycle.hpp"
#include "RuntimeSceneState.hpp"
#include "RuntimeSceneUpdate.hpp"
#include "RuntimeSoundThreads.hpp"
#include "SceneRendererWorldBuffer.hpp"
#include "StageTimer.hpp"
#include "TextSurface.hpp"
#include <mmsystem.h>

int LoadRuntimeVersionData();
void LoadSoundEffectSamples();
extern TextRandomStateView g_AnimationRandomState;
extern void (__cdecl *g_AfterPrimarySurfaceDraw)();
extern void (__cdecl *g_AfterSecondarySurfaceDraw)();

namespace
{
struct RuntimeTaskStartupView
{
    unsigned char unknown000[0x1bc];
    CreatedAnimationVmView *primaryVm, *secondaryVm, *overlayVm;
    unsigned char unknown1c8[0x594 - 0x1c8];
    DWORD startupTime;
};

typedef char RuntimeTaskStartupOffsets[(offsetof(RuntimeTaskStartupView, primaryVm) == 0x1bc &&
    offsetof(RuntimeTaskStartupView, startupTime) == 0x594) ? 1 : -1];

__forceinline CallbackTaskView *MakeDrawTask(TaskCallback draw)
{
    CallbackTaskView *task = new CallbackTaskView;
    task->flags.value |= 3;
    task->callback = draw;
    task->initialize = 0;
    task->remove = 0;
    task->context = &g_MainRuntime;
    return task;
}
}

int __fastcall InitializeRuntimeTickTask(void *)
{
    LoadRuntimeVersionData();
    g_AnimationTimeScale = 1.0f;
    RuntimeSceneState(&g_MainRuntime).clearColor = 0xff000000;
    InitializeRuntimeCameras(&g_MainRuntime);
    RuntimeTaskStartupView &startup = reinterpret_cast<RuntimeTaskStartupView &>(g_MainRuntime);
    DWORD ticks = timeGetTime();
    startup.startupTime = ticks;
    g_TextRandomState.seed = static_cast<unsigned short>(ticks);
    g_AnimationRandomState.seed = static_cast<unsigned short>(ticks);
    DWORD threadId;
    g_SoundEffectWorker = CreateThread(0, 0,
        reinterpret_cast<LPTHREAD_START_ROUTINE>(LoadSoundEffectSamples), &g_BulletSoundPlayer, 0, &threadId);
    CreateRuntimeFrameTiming();
    InitializeSceneRendererWorldBuffer();
    InitializeTextResources();
    startup.primaryVm = new CreatedAnimationVmView;
    startup.secondaryVm = new CreatedAnimationVmView;
    startup.overlayVm = new CreatedAnimationVmView;
    g_AfterPrimarySurfaceDraw = 0;
    g_AfterSecondarySurfaceDraw = 0;
    return 0;
}

int RegisterRuntimeTasks()
{
    RuntimeSceneStateView &scene = RuntimeSceneState(&g_MainRuntime);
    scene.current = -2;
    scene.next = 0;
    scene.unknown560 = 0;

    CallbackTaskView *tick = new CallbackTaskView;
    tick->flags.value |= 3;
    tick->callback = reinterpret_cast<TaskCallback>(UpdateRuntimeFrame);
    tick->remove = 0;
    tick->context = &g_MainRuntime;
    tick->initialize = InitializeRuntimeTickTask;
    int result = RegisterTickTask(tick, 1);
    if (result != 0)
        return result;

    RegisterDrawTask(MakeDrawTask(BeginRuntimeDraw), 1);
    RegisterDrawTask(MakeDrawTask(SelectSecondaryRuntimeTarget), 12);
    RegisterDrawTask(MakeDrawTask(DrawPrimarySurfaceAnimation), 14);
    RegisterDrawTask(MakeDrawTask(SelectPrimaryRuntimeTarget), 38);
    RegisterDrawTask(MakeDrawTask(DrawSecondarySurfaceAnimation), 40);
    RegisterDrawTask(MakeDrawTask(SelectRuntimeBackBuffer), 50);
    RegisterDrawTask(MakeDrawTask(DrawRuntimeSurfaceOverlay), 51);
    RegisterDrawTask(MakeDrawTask(EndRuntimeDraw), 74);
    return 0;
}
