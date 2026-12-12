#include "RuntimeScreenshot.hpp"
#include "RuntimeSurfaces.hpp"
#include "AnimationRenderTargets.hpp"
#include "RuntimeDeviceState.hpp"
#include "RuntimeFrameTiming.hpp"
#include "SceneCompletionTiming.hpp"

void __stdcall HandleRuntimeScreenshotHotkey(MainRuntimeView *self);

void __stdcall PresentRuntimeDevice(MainRuntimeView *self)
{
    HandleRuntimeScreenshotHotkey(self);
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
    if (g_RuntimeFrameTiming) UpdateRuntimeFrameTiming();
    if (g_SceneCompletionTiming) SettleSceneCompletionTiming();
}
