#include "StageSceneOverlay.hpp"
#include "AnimationBatchRendering.hpp"
#include "SceneAnimationLayer.hpp"
#include "StageTimerAdd.hpp"
#include <string.h>

namespace
{
struct StageOverlayView
{
    unsigned char unknown000[0x27b4];
    unsigned int tint;
    int accent;
    unsigned char unknown27bc[0x3664 - 0x27bc];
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

// Complete overlay pass, including the fade transition and restoration of
// render state after the stage's foreground layers.
int __stdcall DrawStageSceneOverlay(StageScriptView *self)
{
    StageOverlayView *overlay = reinterpret_cast<StageOverlayView *>(self);
    if (self->flags & 8) return 1;
    if (!(self->flags & 4) || self->delay.current < 60)
    {
        CopyCamera(overlay);
        Fog(FALSE);
        State(D3DRS_ZWRITEENABLE, FALSE);
        State(D3DRS_ZFUNC, D3DCMP_ALWAYS);
        DrawSceneAnimationLayer(g_AnimationManager, 27);
        State(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
        DrawSceneAnimationLayer(g_AnimationManager, 28);
        State(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
        State(D3DRS_FOGCOLOR, overlay->camera.fogColor);
        State(D3DRS_FOGSTART, FloatBits(overlay->camera.fogStart));
        State(D3DRS_FOGEND, FloatBits(overlay->camera.fogEnd));
    }
    if ((self->flags & 4) && self->delay.current >= 30)
        reinterpret_cast<unsigned char *>(&overlay->tint)[3] = 0;
    if (self->flags & 1)
    {
        State(D3DRS_ZWRITEENABLE, FALSE);
        Fog(TRUE);
        DrawStageSceneLayer(self, 8);
        DrawStageSceneLayer(self, 9);
        DrawStageSceneLayer(self, 10);
        DrawStageSceneLayer(self, 11);
        Batch()->Flush();
    }
    AnimationManagerView *renderer = g_AnimationManager;
    RestoreTint(overlay, renderer);
    if (self->delay.current > 0)
    {
        AddStageTimer(&self->delay, -1.0f);
        if (self->delay.current <= 0)
        {
            reinterpret_cast<unsigned char *>(&overlay->tint)[3] = 0xff;
            if (self->flags & 2) self->flags |= 8;
            self->flags &= ~6u;
            overlay->tint = 0x00ffffff;
        }
    }
    reinterpret_cast<AnimationDrawBatchView *>(renderer)->Flush();
    Device()->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
    State(D3DRS_ZFUNC, D3DCMP_ALWAYS);
    Fog(FALSE);
    return 1;
}
