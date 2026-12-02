#include "AnimationVmMode8.hpp"
#include "AnimationQuadSubmission.hpp"
#include "AnimationBatchRendering.hpp"
#include "MainRuntime.hpp"

extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationX(D3DMATRIX *,float);
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationY(D3DMATRIX *,float);
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationZ(D3DMATRIX *,float);
extern "C" D3DMATRIX *WINAPI D3DXMatrixMultiply(D3DMATRIX *,const D3DMATRIX *,const D3DMATRIX *);
float __stdcall PlayerCameraAbsolute(float value);

namespace
{
struct Mode8VmView
{
    unsigned char unknown000[0x24];
    CameraVector rotation;
    unsigned char unknown030[0x58-0x30];
    float repeatX, repeatY, width, height, offsetU, offsetV;
    unsigned char unknown070[0x84-0x70];
    float u0, v0;
    unsigned char unknown08c[0x304-0x8c];
    D3DMATRIX baseMatrix, worldMatrix, textureMatrix;
    unsigned int color, color2;
    unsigned char unknown3cc[0x444-0x3cc];
    CameraVector offset;
};
struct Mode8ManagerView
{
    unsigned char unknown000[0x4bd640];
    unsigned int textureFactor;
    AnimationDocumentTextureView *texture;
    unsigned char state648, state649, vertexMode;
    unsigned char unknown4bd64b[4], textureStageMode;
    AnimationSpriteView *sprite;
    IDirect3DVertexBuffer9 *vertexBuffer;
    unsigned char unknown4bd658[0x897310-0x4bd658];
    unsigned char blue, green, red, alpha;
    int modulateColor;
};
typedef char Mode8MatrixOffset[(offsetof(Mode8VmView,worldMatrix)==0x344)?1:-1];
typedef char Mode8ColorOffset[(offsetof(Mode8VmView,color)==0x3c4)?1:-1];
typedef char Mode8OffsetOffset[(offsetof(Mode8VmView,offset)==0x444)?1:-1];
typedef char Mode8StageOffset[(offsetof(Mode8ManagerView,textureStageMode)==0x4bd64f)?1:-1];
typedef char Mode8ModulationOffset[(offsetof(Mode8ManagerView,modulateColor)==0x897314)?1:-1];
static __forceinline IDirect3DDevice9 *Device()
{
    return static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice);
}
static __forceinline unsigned char ScaleChannel(unsigned char color,unsigned char factor)
{
    unsigned int value=(static_cast<unsigned int>(color)*factor)>>7;
    return static_cast<unsigned char>(value<256?value:255);
}
}

int __stdcall DrawAnimationMode8(AnimationManagerView *manager,CreatedAnimationVmView *vm)
{
    Mode8VmView *data=reinterpret_cast<Mode8VmView *>(vm);
    Mode8ManagerView *state=reinterpret_cast<Mode8ManagerView *>(manager);
    if (!(vm->flags&1) || !(vm->flags&2) || !(data->color>>24)) return -1;
    AnimationDrawBatchView *batch=reinterpret_cast<AnimationDrawBatchView *>(manager);
    if (batch->pendingQuads) batch->Flush();
    if (!(vm->flags&0x8000) && (vm->flags&0xc))
    {
        data->worldMatrix=data->baseMatrix;
        data->worldMatrix._11=vm->scaleX*vm->scale040[0]*data->worldMatrix._11;
        data->worldMatrix._22=vm->scaleY*vm->scale040[1]*data->worldMatrix._22;
        vm->flags&=~8u;
        D3DMATRIX rotation;
        if (data->rotation.x!=0)
        {
            D3DXMatrixRotationX(&rotation,data->rotation.x);
            D3DXMatrixMultiply(&data->worldMatrix,&data->worldMatrix,&rotation);
        }
        if (data->rotation.y!=0)
        {
            D3DXMatrixRotationY(&rotation,data->rotation.y);
            D3DXMatrixMultiply(&data->worldMatrix,&data->worldMatrix,&rotation);
        }
        if (data->rotation.z!=0)
        {
            D3DXMatrixRotationZ(&rotation,data->rotation.z);
            D3DXMatrixMultiply(&data->worldMatrix,&data->worldMatrix,&rotation);
        }
        vm->flags&=~4u;
    }
    D3DMATRIX world=data->worldMatrix;
    unsigned int flags=vm->flags;
    switch ((flags>>20)&3)
    {
    case 0: world._41=vm->position.x+vm->origin.x+data->offset.x; break;
    case 1:
        {
            double center=vm->position.x+vm->origin.x+data->offset.x;
            float half=static_cast<float>(data->width*vm->scale040[0]*vm->scaleX*0.5);
            world._41=static_cast<float>(center-PlayerCameraAbsolute(half));
        }
        break;
    case 2:
        {
            float half=static_cast<float>(data->width*vm->scale040[0]*vm->scaleX*0.5);
            float extent=PlayerCameraAbsolute(half);
            world._41=vm->position.x+vm->origin.x+data->offset.x+extent;
        }
        break;
    }
    switch ((flags>>22)&3)
    {
    case 0: world._42=vm->position.y+vm->origin.y+data->offset.y; break;
    case 1:
        {
            double center=vm->position.y+vm->origin.y+data->offset.y;
            float half=static_cast<float>(data->height*vm->scale040[1]*vm->scaleY*0.5);
            world._42=static_cast<float>(center-PlayerCameraAbsolute(half));
        }
        break;
    case 2:
        {
            float half=static_cast<float>(data->height*vm->scale040[1]*vm->scaleY*0.5);
            float extent=PlayerCameraAbsolute(half);
            world._42=vm->position.y+vm->origin.y+data->offset.y+extent;
        }
        break;
    }
    world._43=vm->position.z+vm->origin.z;
    ApplyAnimationQuadState(manager,vm);
    unsigned int color=(vm->flags&0x30000)?data->color2:data->color;
    if (state->modulateColor)
    {
        unsigned char *channels=reinterpret_cast<unsigned char *>(&color);
        channels[2]=ScaleChannel(channels[2],state->red);
        channels[1]=ScaleChannel(channels[1],state->green);
        channels[0]=ScaleChannel(channels[0],state->blue);
        channels[3]=ScaleChannel(channels[3],state->alpha);
    }
    if (state->textureFactor!=color)
    {
        batch->Flush();
        state->textureFactor=color;
        Device()->SetRenderState(D3DRS_TEXTUREFACTOR,color);
    }
    world._43=vm->position.z+vm->origin.z+data->offset.z;
    Device()->SetTransform(D3DTS_WORLD,&world);
    AnimationDocumentTextureView *texture=vm->sprite->texture;
    if (state->texture!=texture)
    {
        state->texture=texture;
        Device()->SetTexture(0,texture->texture);
    }
    AnimationSpriteView *sprite=vm->sprite;
    // The target tests U twice; V alone does not invalidate this cache.
    if (state->sprite!=sprite || data->offsetU!=0 || data->repeatX!=1 || data->repeatY!=1)
    {
        state->sprite=sprite;
        D3DMATRIX transform=data->textureMatrix;
        transform._31=data->u0+data->offsetU;
        transform._32=data->v0+data->offsetV;
        transform._11=data->repeatX*transform._11;
        transform._22=data->repeatY*transform._22;
        Device()->SetTransform(D3DTS_TEXTURE0,&transform);
    }
    if (state->vertexMode!=2)
    {
        Device()->SetStreamSource(0,state->vertexBuffer,0,20);
        Device()->SetFVF(D3DFVF_XYZ|D3DFVF_TEX1);
        Device()->SetTextureStageState(0,D3DTSS_ALPHAARG2,D3DTA_TFACTOR);
        Device()->SetTextureStageState(0,D3DTSS_COLORARG2,D3DTA_TFACTOR);
        state->vertexMode=2;
    }
    if (reinterpret_cast<Mode8ManagerView *>(g_AnimationManager)->textureStageMode!=1)
    {
        Device()->SetTextureStageState(0,D3DTSS_ALPHAOP,D3DTOP_MODULATE);
        Device()->SetTextureStageState(0,D3DTSS_COLOROP,D3DTOP_MODULATE);
        reinterpret_cast<Mode8ManagerView *>(g_AnimationManager)->textureStageMode=1;
    }
    Device()->DrawPrimitive(D3DPT_TRIANGLESTRIP,0,2);
    return 0;
}
