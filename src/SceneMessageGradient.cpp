#include "SceneMessageGradient.hpp"
#include "AnimationBatchRendering.hpp"
#include "MainRuntime.hpp"
#include "CameraVector.hpp"
#include <d3d9.h>

struct SceneMessageVertexView { CameraVector position; float rhw; unsigned int color; };
typedef char SceneMessageGradientVertexSize[(sizeof(SceneMessageVertexView) == 20) ? 1 : -1];

static __forceinline IDirect3DDevice9 *Device()
{
    return static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice);
}

static __forceinline CameraVector Position(float x, float y, float z)
{
    CameraVector result;
    result.x = x;
    result.y = y;
    result.z = z;
    return result;
}

void __stdcall DrawSceneMessageGradientRectangle(const SceneMessageRectView *rectangle,
    unsigned int topLeft, unsigned int topRight, unsigned int bottomLeft, unsigned int bottomRight)
{
    reinterpret_cast<AnimationDrawBatchView *>(g_AnimationManager)->Flush();
    SceneMessageVertexView vertices[4];
    vertices[0].position = Position(rectangle->left, rectangle->top, 0.0f);
    vertices[1].position = Position(rectangle->right, rectangle->top, 0.0f);
    vertices[2].position = Position(rectangle->left, rectangle->bottom, 0.0f);
    vertices[3].position = Position(rectangle->right, rectangle->bottom, 0.0f);
    vertices[0].rhw = vertices[1].rhw = vertices[2].rhw = vertices[3].rhw = 1.0f;
    vertices[0].color = topLeft;
    vertices[1].color = topRight;
    vertices[2].color = bottomLeft;
    vertices[3].color = bottomRight;
    Device()->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
    Device()->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
    Device()->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
    Device()->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
    Device()->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
    Device()->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE);
    Device()->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, vertices, sizeof(SceneMessageVertexView));
    AnimationDrawBatchView *manager = reinterpret_cast<AnimationDrawBatchView *>(g_AnimationManager);
    manager->state64a = 0xff;
    manager->unknown4bd650 = 0;
    manager->unknown4bd644 = 0;
    manager->state649 = 0xff;
    manager->state648 = 7;
    manager->state64b = 0xff;
    Device()->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    Device()->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    Device()->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    Device()->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
}
