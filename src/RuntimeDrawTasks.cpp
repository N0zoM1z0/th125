#include "RuntimeDrawTasks.hpp"
#include "AnimationBatchRendering.hpp"
#include "MainRuntime.hpp"
#include "RuntimeCamera.hpp"
#include "RuntimeSceneState.hpp"
#include "SceneAnimationLayer.hpp"

extern void (__cdecl *g_AfterPrimarySurfaceDraw)();
extern void (__cdecl *g_AfterSecondarySurfaceDraw)();

namespace
{
struct RuntimeDrawTargetsView
{
    unsigned char unknown000[0x1ac];
    IDirect3DSurface9 *primary, *secondary, *backBuffer;
    unsigned char unknown1b8[4];
    CreatedAnimationVmView *primaryVm, *secondaryVm, *overlayVm;
};

struct RuntimeDrawCameraView
{
    unsigned char unknown000[0x31c];
    RuntimeCameraView camera2D;
    unsigned char unknown40c[0x54c - 0x31c - sizeof(RuntimeCameraView)];
    RuntimeCameraView *current;
    int mode;
};

struct RuntimeDrawCacheView
{
    unsigned char unknown000[0xb0];
    float scaleX, scaleY;
    unsigned char unknown0b8[0x4bd644 - 0xb8];
    IDirect3DBaseTexture9 *texture;
    unsigned char blendMode, state649, state64a, state64b, state64c, unknown64d, samplerMode, textureStageMode;
    unsigned int state650;
    unsigned char unknown4bd654[0x897310 - 0x4bd654];
    D3DCOLOR modulationColor;
    int modulationEnabled;
};

typedef char RuntimeDrawCameraOffsets[(offsetof(RuntimeDrawCameraView, current) == 0x54c &&
    offsetof(RuntimeDrawCameraView, mode) == 0x550) ? 1 : -1];
typedef char RuntimeDrawTargetOffsets[(offsetof(RuntimeDrawTargetsView, primary) == 0x1ac &&
    offsetof(RuntimeDrawTargetsView, primaryVm) == 0x1bc) ? 1 : -1];
typedef char RuntimeDrawCacheOffsets[(offsetof(RuntimeDrawCacheView, state650) == 0x4bd650 &&
    offsetof(RuntimeDrawCacheView, modulationColor) == 0x897310) ? 1 : -1];

inline RuntimeDrawTargetsView &Targets()
{
    return reinterpret_cast<RuntimeDrawTargetsView &>(g_MainRuntime);
}

inline IDirect3DDevice9 *Device()
{
    return static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice);
}

inline AnimationDrawBatchView *Batch()
{
    return reinterpret_cast<AnimationDrawBatchView *>(g_AnimationManager);
}

__forceinline void ClearSurfaceViewport()
{
    const D3DVIEWPORT9 &viewport = g_RuntimeCameraSquare.viewport;
    D3DRECT area;
    area.x1 = viewport.X;
    area.y1 = viewport.Y;
    area.x2 = viewport.X + viewport.Width;
    area.y2 = viewport.Y + viewport.Height;
    Device()->Clear(1, &area, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER,
        RuntimeSceneState(&g_MainRuntime).clearColor, 1.0f, 0);
}

__forceinline void DrawSurfaceAnimation(CreatedAnimationVmView *&vm, int layer, void (__cdecl *&afterDraw)())
{
    Device()->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
    RenderAnimationVm(vm, g_AnimationManager);
    DrawSceneAnimationLayer(g_AnimationManager, layer);
    Batch()->Flush();
    if (afterDraw)
        afterDraw();
}
}

int __fastcall BeginRuntimeDraw(void *context)
{
    MainRuntimeView *runtime = static_cast<MainRuntimeView *>(context);
    if (Targets().primary)
    {
        Device()->Clear(0, 0, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0xffffffff, 1.0f, 0);
        Device()->SetRenderTarget(0, Targets().primary);
        ClearSurfaceViewport();
    }
    else
    {
        Device()->Clear(0, 0, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER,
            RuntimeSceneState(&g_MainRuntime).clearColor, 1.0f, 0);
    }

    RuntimeDrawCacheView *cache = reinterpret_cast<RuntimeDrawCacheView *>(g_AnimationManager);
    cache->scaleX = cache->scaleY = 0.0f;
    cache->state650 = 0;
    cache->texture = 0;
    cache->modulationEnabled = 0;
    cache->state649 = 0xff;
    cache->blendMode = 7;
    cache->state64b = 0xff;
    cache->state64c = 0xff;
    cache->modulationColor = 0x80808080;
    cache->samplerMode = 0xff;
    cache->textureStageMode = 0xff;
    cache->state64a = 0xff;

    RuntimeDrawCameraView *camera = reinterpret_cast<RuntimeDrawCameraView *>(runtime);
    camera->current = &camera->camera2D;
    camera->current->Apply();
    static_cast<IDirect3DDevice9 *>(runtime->d3dDevice)->SetViewport(&camera->current->viewport);
    camera->mode = 1;
    return 1;
}

int __fastcall SelectSecondaryRuntimeTarget(void *)
{
    if (Targets().primary)
    {
        Batch()->Flush();
        Device()->SetRenderTarget(0, Targets().secondary);
        ClearSurfaceViewport();
    }
    return 1;
}

int __fastcall DrawPrimarySurfaceAnimation(void *)
{
    if (Targets().primary)
        DrawSurfaceAnimation(Targets().primaryVm, 29, g_AfterPrimarySurfaceDraw);
    return 1;
}

int __fastcall SelectPrimaryRuntimeTarget(void *)
{
    if (Targets().primary)
    {
        Batch()->Flush();
        Device()->SetRenderTarget(0, Targets().primary);
        ClearSurfaceViewport();
    }
    return 1;
}

int __fastcall DrawSecondarySurfaceAnimation(void *)
{
    if (Targets().primary)
        DrawSurfaceAnimation(Targets().secondaryVm, 30, g_AfterSecondarySurfaceDraw);
    return 1;
}

int __fastcall SelectRuntimeBackBuffer(void *)
{
    if (Targets().primary)
    {
        Batch()->Flush();
        Device()->SetRenderTarget(0, Targets().backBuffer);
        Device()->Clear(0, 0, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER,
            RuntimeSceneState(&g_MainRuntime).clearColor, 1.0f, 0);
    }
    return 1;
}

int __fastcall DrawRuntimeSurfaceOverlay(void *)
{
    if (Targets().primary)
    {
        RenderAnimationVm(Targets().overlayVm, g_AnimationManager);
        Targets().overlayVm->default3c4 = 0xffffffff;
        Batch()->Flush();
    }
    return 1;
}

int __fastcall EndRuntimeDraw(void *)
{
    Batch()->Flush();
    g_RuntimeCamera3D.scaleY = g_RuntimeCamera3D.scaleX = 0.0f;
    return 1;
}
