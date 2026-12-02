#include "PhotoFrameRectangle.hpp"
#include "AnimationRuntime.hpp"
#include "MainRuntime.hpp"
#include <d3d9.h>

namespace
{
struct PhotoFrameVertex
{
    float x, y, z, rhw;
    unsigned int color;
};
struct PhotoFrameBatchView
{
    unsigned char unknown000[0xac];
    unsigned int drawCalls;
    unsigned char unknown0b0[0x4bd64a-0xb0];
    unsigned char state64a;
    unsigned char unknown4bd64b[4];
    unsigned char textureStageMode;
    unsigned char unknown4bd650[0x88d6b8-0x4bd650];
    PhotoFrameVertex *cursor;
};
typedef char PhotoFrameVertexSize[(sizeof(PhotoFrameVertex)==20)?1:-1];
typedef char PhotoFrameStateOffset[(offsetof(PhotoFrameBatchView,state64a)==0x4bd64a)?1:-1];
typedef char PhotoFrameStageOffset[(offsetof(PhotoFrameBatchView,textureStageMode)==0x4bd64f)?1:-1];
typedef char PhotoFrameCursorOffset[(offsetof(PhotoFrameBatchView,cursor)==0x88d6b8)?1:-1];
static __forceinline IDirect3DDevice9 *Device()
{
    return static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice);
}
}

int __stdcall DrawPhotoFrameRectangle(float x,float y,float width,float height,float angle)
{
    PhotoFrameBatchView *manager=reinterpret_cast<PhotoFrameBatchView *>(g_AnimationManager);
    PhotoFrameVertex *vertices=manager->cursor;
    float sine=0, cosine=1;
    if (angle!=0)
    {
        // The target uses one x87 FSINCOS and rounds both results to float.
        __asm {
            fld angle
            fsincos
            fstp cosine
            fstp sine
        }
    }
    width=static_cast<float>(width*0.5);
    height=static_cast<float>(height*0.5);
    vertices[0].x=x+(width*cosine-height*sine);
    vertices[0].y=cosine*height+sine*width+y;
    vertices[0].z=0;
    vertices[1].x=x-(sine*height+cosine*width);
    vertices[1].y=y+(cosine*height-sine*width);
    vertices[1].z=0;
    vertices[2].x=sine*height+cosine*width+x;
    vertices[2].y=(sine*width-cosine*height)+y;
    vertices[2].z=0;
    vertices[3].x=(sine*height-cosine*width)+x;
    vertices[3].y=y-(sine*width+cosine*height);
    vertices[3].z=0;
    vertices[0].color=vertices[1].color=vertices[2].color=vertices[3].color=0x01000000;
    vertices[0].rhw=vertices[1].rhw=vertices[2].rhw=vertices[3].rhw=1;
    if (reinterpret_cast<PhotoFrameBatchView *>(g_AnimationManager)->textureStageMode)
    {
        Device()->SetTextureStageState(0,D3DTSS_ALPHAOP,D3DTOP_SELECTARG2);
        Device()->SetTextureStageState(0,D3DTSS_COLOROP,D3DTOP_SELECTARG2);
        reinterpret_cast<PhotoFrameBatchView *>(g_AnimationManager)->textureStageMode=0;
    }
    if (manager->state64a!=1)
    {
        Device()->SetTextureStageState(0,D3DTSS_ALPHAARG2,D3DTA_DIFFUSE);
        Device()->SetTextureStageState(0,D3DTSS_COLORARG2,D3DTA_DIFFUSE);
        manager->state64a=1;
    }
    Device()->SetFVF(D3DFVF_XYZRHW|D3DFVF_DIFFUSE);
    Device()->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,2,manager->cursor,sizeof(PhotoFrameVertex));
    manager->cursor+=4;
    ++manager->drawCalls;
    return 0;
}
