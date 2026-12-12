#include "RuntimeFramePacing.hpp"
#include "RuntimeScreenshot.hpp"
#include "RuntimeSurfaces.hpp"
#include "AnimationRenderTargets.hpp"
#include "RuntimeDeviceState.hpp"
#include "RuntimeFrameTiming.hpp"
#include "SceneCompletionTiming.hpp"
#include "SceneClock.hpp"

void __stdcall HandleRuntimeScreenshotHotkey(MainRuntimeView *self);

namespace
{
inline IDirect3DDevice9 *FrameDevice()
{
    return static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice);
}
}

void __stdcall PresentRuntimeFrameFixed(RuntimeFramePacingView *self)
{
    double now = ReadSceneClock();
    self->frameStart = now;
    const int estimate = static_cast<int>((self->lastPresent + g_RuntimeFrameInterval - now) * 1000.0 - 2.5);
    self->estimatedDelayMs = estimate;
    if (self->delayTuning[self->delayMode].delayMs >= estimate)
    {
        self->delayTuning[self->delayMode].delayMs = estimate < 0 ? 0 : estimate;
        self->delayTuning[self->delayMode].consecutiveOverestimates = 0;
    }
    else if (++self->delayTuning[self->delayMode].consecutiveOverestimates >= 15)
    {
        if (self->delayTuning[self->delayMode].delayMs < self->delayTuning[self->delayMode].maximumMs)
            ++self->delayTuning[self->delayMode].delayMs;
        self->delayTuning[self->delayMode].consecutiveOverestimates = 0;
    }
    if (self->estimatedDelayMs < 0)
        self->estimatedDelayMs = 0;

    D3DRASTER_STATUS raster;
    raster.ScanLine = 0;
    now = ReadSceneClock();
    if (now < self->beforePresent)
        self->beforePresent = now;
    if (now - self->beforePresent < 1.0 / 59.0)
    {
        while (ReadSceneClock() - self->beforePresent < 0.013)
            Sleep(1);
        UINT previousLine = raster.ScanLine;
        raster.InVBlank = FALSE;
        while (FrameDevice()->GetRasterStatus(0, &raster) == D3D_OK &&
            previousLine <= raster.ScanLine && raster.ScanLine != 0 && !raster.InVBlank)
            previousLine = raster.ScanLine;
    }
    else if (self->delayTuning[self->delayMode].delayMs > 0)
    {
        --self->delayTuning[self->delayMode].delayMs;
    }

    self->beforePresent = ReadSceneClock();
    HandleRuntimeScreenshotHotkey(reinterpret_cast<MainRuntimeView *>(self));
    if (FAILED(FrameDevice()->Present(0, 0, 0, 0)))
    {
        ReleaseRuntimeSurfaces();
        ReleaseAnimationRenderTargets();
        FrameDevice()->Reset(&ScreenshotPresentation());
        RecreateAnimationRenderTargets();
        EnsureRuntimeSurfaces(&g_MainRuntime);
        InitializeRuntimeDeviceState();
        *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x574) = 2;
    }
    if (g_RuntimeFrameTiming)
        UpdateRuntimeFrameTiming();
    if (g_SceneCompletionTiming)
        SettleSceneCompletionTiming();
    ReadSceneClock();
    if (self->delayTuning[self->delayMode].delayMs > 0)
        Sleep(self->delayTuning[self->delayMode].delayMs);
    self->lastPresent = ReadSceneClock();
}
