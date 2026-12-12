#include "RuntimeFramePacing.hpp"
#include "RuntimeScreenshot.hpp"
#include "RuntimeSurfaces.hpp"
#include "AnimationRenderTargets.hpp"
#include "RuntimeDeviceState.hpp"
#include "RuntimeFrameTiming.hpp"
#include "SceneCompletionTiming.hpp"
#include "SceneClock.hpp"

void __stdcall HandleRuntimeScreenshotHotkey(MainRuntimeView *self);

// The paced path records clock samples before and after the presentation
// and sleeps only for the positive part of the remaining 60Hz interval.
void __stdcall PresentRuntimeFramePaced(RuntimeFramePacingView *self)
{
    double now = ReadSceneClock();
    self->frameStart = now;
    if (reinterpret_cast<unsigned char *>(&g_MainRuntime)[0x1eb] == 1)
    {
        double elapsed = now - self->lastPresent;
        if (elapsed < g_RuntimeFrameInterval && elapsed > 0.0)
        {
            int delay = static_cast<int>((self->lastPresent + g_RuntimeFrameInterval - now) * 1000.0 - 3.5);
            if (delay > 0) Sleep(delay);
        }
    }
    self->beforePresent = ReadSceneClock();
    HandleRuntimeScreenshotHotkey(reinterpret_cast<MainRuntimeView *>(self));
    if (FAILED(static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->Present(0, 0, 0, 0)))
    {
        ReleaseRuntimeSurfaces();
        ReleaseAnimationRenderTargets();
        static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->Reset(&ScreenshotPresentation());
        RecreateAnimationRenderTargets();
        EnsureRuntimeSurfaces(&g_MainRuntime);
        InitializeRuntimeDeviceState();
        *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x574) = 2;
    }
    self->lastPresent = ReadSceneClock();
    if (g_RuntimeFrameTiming) UpdateRuntimeFrameTiming();
    if (g_SceneCompletionTiming) SettleSceneCompletionTiming();
}
