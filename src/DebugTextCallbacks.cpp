#include "DebugTextLifecycle.hpp"
#include "DebugTextRendering.hpp"
#include "RuntimeCamera.hpp"
#include "AnimationBatchRendering.hpp"
#include "MainRuntime.hpp"

namespace
{
struct DebugTextTailView
{
    DebugTextManagerView manager;
    int defaultAdvance;
    int frameCounter;
};
typedef char DebugTextFrameOffset[(offsetof(DebugTextTailView, frameCounter) == 0x1c838) ? 1 : -1];
}

int __fastcall DebugTextTickCallback(void *context)
{
    DebugTextManagerView *self = static_cast<DebugTextManagerView *>(context);
    ResetDebugTextDefaults(self);
    UpdateDebugTextQueue(self);
    ++reinterpret_cast<DebugTextTailView *>(self)->frameCounter;
    return 1;
}

int __fastcall DebugTextDrawCallback(void *context)
{
    return RenderDebugTextPass(static_cast<DebugTextManagerView *>(context), 0);
}

int __fastcall DebugTextOverlayCallback(void *context)
{
    return DrawDebugTextOverlay(static_cast<DebugTextManagerView *>(context));
}

int __stdcall DrawDebugTextOverlay(DebugTextManagerView *self)
{
    reinterpret_cast<AnimationDrawBatchView *>(g_AnimationManager)->Flush();
    RenderDebugTextPass(self, 1);
    reinterpret_cast<AnimationDrawBatchView *>(g_AnimationManager)->Flush();
    g_CurrentRuntimeCamera = &g_RuntimeCamera2D;
    g_RuntimeCamera2D.Apply();
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetViewport(&g_CurrentRuntimeCamera->viewport);
    g_RuntimeCameraMode = 1;
    return 1;
}
