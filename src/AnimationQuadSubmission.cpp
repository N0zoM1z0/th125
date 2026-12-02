#include "AnimationQuadSubmission.hpp"
#include "AnimationBatchRendering.hpp"
#include "MainRuntime.hpp"

struct AnimationQuadStateManagerView
{
    unsigned char unknown000[0xa8];
    unsigned int quadCalls;
    unsigned char unknown0ac[0x4bd648 - 0xac];
    unsigned char blendMode;
    unsigned char unknown4bd649[5];
    unsigned char samplerMode;
};

static __forceinline IDirect3DDevice9 *QuadDevice()
{
    return static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice);
}

void __stdcall ApplyAnimationQuadState(AnimationManagerView *manager,
    CreatedAnimationVmView *vm)
{
    AnimationQuadStateManagerView *state = reinterpret_cast<AnimationQuadStateManagerView *>(manager);
    if (state->blendMode != ((vm->flags >> 5) & 7))
    {
        reinterpret_cast<AnimationDrawBatchView *>(manager)->Flush();
        state->blendMode = static_cast<unsigned char>((vm->flags >> 5) & 7);
        switch (state->blendMode)
        {
        case 0:
            QuadDevice()->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            QuadDevice()->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
            QuadDevice()->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
            break;
        case 1:
            QuadDevice()->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            QuadDevice()->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
            QuadDevice()->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
            break;
        case 2:
            QuadDevice()->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            QuadDevice()->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
            QuadDevice()->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_REVSUBTRACT);
            break;
        case 3:
            QuadDevice()->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
            QuadDevice()->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO);
            QuadDevice()->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
            break;
        case 4:
            QuadDevice()->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_INVDESTCOLOR);
            QuadDevice()->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
            QuadDevice()->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
            break;
        case 6:
            QuadDevice()->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_INVSRCCOLOR);
            QuadDevice()->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
            QuadDevice()->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
            break;
        case 5:
            QuadDevice()->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR);
            QuadDevice()->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO);
            QuadDevice()->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
            break;
        }
    }
    if (state->samplerMode != ((vm->flags2 >> 2) & 1))
    {
        reinterpret_cast<AnimationDrawBatchView *>(manager)->Flush();
        state->samplerMode = static_cast<unsigned char>((vm->flags2 >> 2) & 1);
        if (!state->samplerMode)
        {
            QuadDevice()->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
            QuadDevice()->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
        }
        else
        {
            QuadDevice()->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_POINT);
            QuadDevice()->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_POINT);
        }
    }
    ++state->quadCalls;
}

int __stdcall AppendAnimationQuad(AnimationManagerView *manager,
    const DebugTextQuadView *quad)
{
    AnimationDrawBatchView *batch = reinterpret_cast<AnimationDrawBatchView *>(manager);
    // batchBase is the native advancing write cursor, not a fixed allocation base.
    static_cast<DebugTextVertexView *>(batch->batchBase)[0] = quad->vertices[0];
    static_cast<DebugTextVertexView *>(batch->batchBase)[1] = quad->vertices[1];
    static_cast<DebugTextVertexView *>(batch->batchBase)[2] = quad->vertices[2];
    static_cast<DebugTextVertexView *>(batch->batchBase)[3] = quad->vertices[1];
    static_cast<DebugTextVertexView *>(batch->batchBase)[4] = quad->vertices[2];
    static_cast<DebugTextVertexView *>(batch->batchBase)[5] = quad->vertices[3];
    batch->batchBase = static_cast<DebugTextVertexView *>(batch->batchBase) + 6;
    ++batch->pendingQuads;
    return 0;
}
