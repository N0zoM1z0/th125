#include "AnimationVertexDraw.hpp"
#include "AnimationQuadSubmission.hpp"
#include "AnimationBatchRendering.hpp"
#include "MainRuntime.hpp"

namespace
{
struct VertexDrawManagerView
{
    unsigned char unknown000[0x4bd644];
    AnimationDocumentTextureView *texture;
    unsigned char state648,state649,vertexMode;
    unsigned char unknown4bd64b[4],textureStageMode;
};
typedef char VertexDrawStageOffset[(offsetof(VertexDrawManagerView,textureStageMode)==0x4bd64f)?1:-1];
static __forceinline IDirect3DDevice9 *Device()
{
    return static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice);
}
}

int __stdcall DrawAnimationVertexStrip(CreatedAnimationVmView *vm,AnimationManagerView *manager,void *buffer,unsigned int count)
{
    if (!(vm->flags&1) || !(vm->flags&2) || !(vm->default3c4>>24)) return -1;
    VertexDrawManagerView *state=reinterpret_cast<VertexDrawManagerView *>(manager);
    AnimationDrawBatchView *batch=reinterpret_cast<AnimationDrawBatchView *>(manager);
    if (batch->pendingQuads) batch->Flush();
    AnimationDocumentTextureView *texture=vm->sprite->texture;
    if (state->texture!=texture)
    {
        state->texture=texture;
        Device()->SetTexture(0,texture->texture);
    }
    if (state->vertexMode!=3)
    {
        Device()->SetFVF(D3DFVF_XYZRHW|D3DFVF_DIFFUSE|D3DFVF_TEX1);
        Device()->SetTextureStageState(0,D3DTSS_ALPHAARG2,D3DTA_DIFFUSE);
        Device()->SetTextureStageState(0,D3DTSS_COLORARG2,D3DTA_DIFFUSE);
        state->vertexMode=3;
    }
    ApplyAnimationQuadState(manager,vm);
    if (reinterpret_cast<VertexDrawManagerView *>(g_AnimationManager)->textureStageMode!=1)
    {
        Device()->SetTextureStageState(0,D3DTSS_ALPHAOP,D3DTOP_MODULATE);
        Device()->SetTextureStageState(0,D3DTSS_COLOROP,D3DTOP_MODULATE);
        reinterpret_cast<VertexDrawManagerView *>(g_AnimationManager)->textureStageMode=1;
    }
    Device()->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,count-2,buffer,28);
    return 0;
}

int __stdcall DrawAnimationVertexFan(CreatedAnimationVmView *vm,AnimationManagerView *manager,void *buffer,unsigned int count)
{
    VertexDrawManagerView *state=reinterpret_cast<VertexDrawManagerView *>(manager);
    AnimationDrawBatchView *batch=reinterpret_cast<AnimationDrawBatchView *>(manager);
    if (batch->pendingQuads) batch->Flush();
    if (state->vertexMode!=3)
    {
        Device()->SetFVF(D3DFVF_XYZRHW|D3DFVF_DIFFUSE|D3DFVF_TEX1);
        state->vertexMode=3;
    }
    ApplyAnimationQuadState(manager,vm);
    AnimationDocumentTextureView *texture=vm->sprite->texture;
    if (state->texture!=texture)
    {
        state->texture=texture;
        Device()->SetTexture(0,texture->texture);
    }
    reinterpret_cast<AnimationDrawBatchView *>(g_AnimationManager)->Flush();
    Device()->SetRenderState(D3DRS_ZWRITEENABLE,0);
    if (state->vertexMode!=1)
    {
        Device()->SetTextureStageState(0,D3DTSS_ALPHAARG2,D3DTA_DIFFUSE);
        Device()->SetTextureStageState(0,D3DTSS_COLORARG2,D3DTA_DIFFUSE);
        state->vertexMode=1;
    }
    Device()->DrawPrimitiveUP(D3DPT_TRIANGLEFAN,count-2,buffer,28);
    return 0;
}
