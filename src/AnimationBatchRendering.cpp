#include "AnimationBatchRendering.hpp"
#include "MainRuntime.hpp"
#include <d3d9.h>

static __forceinline IDirect3DDevice9 *Device()
{
    return static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice);
}

void AnimationDrawBatchView::Flush()
{
    if (!pendingQuads) return;
    if (reinterpret_cast<AnimationDrawBatchView *>(g_AnimationManager)->textureStageMode != 1)
    {
        Device()->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        Device()->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        reinterpret_cast<AnimationDrawBatchView *>(g_AnimationManager)->textureStageMode = 1;
    }
    Device()->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    Device()->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    Device()->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1);
    Device()->DrawPrimitiveUP(D3DPT_TRIANGLELIST, pendingQuads * 2, batchBegin, 28);
    ++drawCalls;
    batchBegin = batchBase;
    pendingQuads = 0;
}
