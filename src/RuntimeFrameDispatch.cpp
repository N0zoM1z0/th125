#include "RuntimeFramePacing.hpp"
#include "RuntimeCameraFlat.hpp"
#include "AnimationBatchRendering.hpp"
#include "CallbackTaskRuntime.hpp"
#include "RuntimeThread.hpp"
#include "StageSceneCamera.hpp"
#include "SceneClock.hpp"

extern unsigned int g_RuntimeWindowFlags;
void ResetAnimationBatchBuffers();
extern const double g_RuntimeFrameInterval = 1.0 / 60.0;

namespace
{

inline IDirect3DDevice9 *FrameDevice()
{
    return static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice);
}

inline RuntimeThreadView &FrameWorker()
{
    return *reinterpret_cast<RuntimeThreadView *>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x7f0);
}

enum FramePresenter
{
    PacedPresent,
    FixedStepPresent,
    ImmediatePresent
};

template<FramePresenter present>
__forceinline int TickAndDrawRuntimeFrame(RuntimeFramePacingView *self)
{
    reinterpret_cast<AnimationDrawBatchView *>(g_AnimationManager)->Flush();
    g_CurrentRuntimeCamera = &g_RuntimeCamera2D;
    ApplyFlatCamera(&g_RuntimeCamera2D);
    FrameDevice()->SetViewport(&g_CurrentRuntimeCamera->viewport);
    g_RuntimeCameraMode = 1;
    int result = DispatchTickTasks(reinterpret_cast<CallbackTaskRuntimeView *>(g_CallbackTaskManager));
    if (result == 0)
    {
        FrameWorker().Stop();
        return 1;
    }
    if (result == -1)
    {
        FrameWorker().Stop();
        return 2;
    }

    ++self->drawCounter;
    if (reinterpret_cast<unsigned char *>(&g_MainRuntime)[0x1e6] + 1 <= self->drawCounter)
    {
        FrameDevice()->BeginScene();
        ResetAnimationBatchBuffers();
        *reinterpret_cast<unsigned int *>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x990) = 0xff;
        DisableStageRuntimeFog(&g_MainRuntime);
        DispatchDrawTasks();
        reinterpret_cast<AnimationDrawBatchView *>(g_AnimationManager)->Flush();
        FrameDevice()->SetTexture(0, 0);
        FrameDevice()->EndScene();
        self->drawCounter = 0;
        if (present == FixedStepPresent)
            PresentRuntimeFrameFixed(self);
        else if (present == ImmediatePresent)
            PresentRuntimeDevice(reinterpret_cast<MainRuntimeView *>(self));
        else
            PresentRuntimeFramePaced(self);
    }
    *reinterpret_cast<double *>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x9b8) =
        ReadSceneClock() - self->frameStart;
    return 0;
}
}

int __stdcall DispatchRuntimeFrame(RuntimeFramePacingView *self)
{
    return TickAndDrawRuntimeFrame<PacedPresent>(self);
}

int __stdcall DispatchRuntimeFrameFixed(RuntimeFramePacingView *self)
{
    if (g_RuntimeWindowFlags & 0x10)
    {
        while (self->frameDeadline < self->frameStart)
            self->frameDeadline += g_RuntimeFrameInterval;
    }
    return TickAndDrawRuntimeFrame<FixedStepPresent>(self);
}

int __stdcall DispatchRuntimeFrameUnpaced(RuntimeFramePacingView *self)
{
    double sample = ReadSceneClock();
    self->frameStart = sample;
    if (sample < self->previousFrameStart)
        self->frameDeadline = sample;
    self->previousFrameStart = sample;
    if ((self->frameDeadline - sample) * 1000.0 >= 1.5)
        Sleep(1);
    if (!(self->frameDeadline < self->frameStart))
        return 0;
    while (self->frameDeadline < self->frameStart)
        self->frameDeadline += g_RuntimeFrameInterval;
    return TickAndDrawRuntimeFrame<ImmediatePresent>(self);
}
