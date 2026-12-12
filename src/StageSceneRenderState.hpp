#pragma once
#include "StageSceneOverlay.hpp"
#include "AnimationBatchRendering.hpp"
#include "SceneAnimationLayer.hpp"
#include "StageTimerAdd.hpp"
#include <string.h>

namespace
{
struct StageSceneCounters
{
    unsigned int acceptedObjects, rejectedObjects, drawnPrimitives;
};
struct StageOverlayView
{
    unsigned char unknown000[0x27ac];
    float distanceSquared;
    unsigned int drawCount, tint;
    int accent;
    unsigned char unknown27bc[0x3608 - 0x27bc];
    StageSceneCounters counters;
    unsigned char unknown3614[0x3630 - 0x3614];
    int fadeAge;
    unsigned char unknown3634[0x3664 - 0x3634];
    StageOverlayCameraView camera;
};
struct StageOverlayRuntimeView
{
    unsigned char unknown000[0x204];
    StageOverlayCameraView cameras[3];
    RuntimeCameraView *activeCamera;
    int activeCameraIndex;
    unsigned char unknown554[0x990 - 0x554];
    int fogEnabled;
};
struct StageOverlayTintView
{
    unsigned char unknown000[0x897310];
    unsigned int tint;
    int enabled;
};
typedef char OverlayCameraOffset[(offsetof(StageOverlayView, camera) == 0x3664) ? 1 : -1];
typedef char OverlayRuntimeCameraOffset[(offsetof(StageOverlayRuntimeView, activeCamera) == 0x54c) ? 1 : -1];
typedef char OverlayRuntimeFogOffset[(offsetof(StageOverlayRuntimeView, fogEnabled) == 0x990) ? 1 : -1];

__forceinline StageOverlayRuntimeView &Runtime()
{
    return reinterpret_cast<StageOverlayRuntimeView &>(g_MainRuntime);
}
__forceinline AnimationDrawBatchView *Batch()
{
    return reinterpret_cast<AnimationDrawBatchView *>(g_AnimationManager);
}
__forceinline IDirect3DDevice9 *Device()
{
    return static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice);
}
__forceinline void State(D3DRENDERSTATETYPE state, DWORD value)
{
    Batch()->Flush();
    Device()->SetRenderState(state, value);
}
__forceinline void Fog(int enabled)
{
    if (Runtime().fogEnabled != enabled)
    {
        Batch()->Flush();
        Runtime().fogEnabled = enabled;
        Device()->SetRenderState(D3DRS_FOGENABLE, enabled);
    }
}
__forceinline void CopyCamera(StageOverlayView *self)
{
    Batch()->Flush();
    self->camera.view.scaleX = Runtime().cameras[2].view.scaleX;
    self->camera.view.scaleY = Runtime().cameras[2].view.scaleY;
    Runtime().cameras[2] = self->camera;
    Runtime().activeCamera = &Runtime().cameras[2].view;
    Runtime().cameras[2].view.Apply();
    Device()->SetViewport(&Runtime().activeCamera->viewport);
    Runtime().activeCameraIndex = 2;
}
__forceinline DWORD FloatBits(const float &value)
{
    DWORD bits;
    memcpy(&bits, &value, sizeof(bits));
    return bits;
}
__forceinline void RestoreTint(StageOverlayView *self, AnimationManagerView *renderer)
{
    StageOverlayTintView *tint = reinterpret_cast<StageOverlayTintView *>(renderer);
    tint->enabled = 0;
    tint->tint = 0x80808080;
    if (self->accent)
    {
        tint->enabled = 1;
        tint->tint = 0xff404040;
    }
}
}
