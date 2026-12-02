#include "AnimationVmMode7.hpp"
#include "AnimationQuadDraw.hpp"
#include "RuntimeCamera.hpp"

extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationX(D3DMATRIX *,float);
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationY(D3DMATRIX *,float);
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationZ(D3DMATRIX *,float);
extern "C" D3DMATRIX *WINAPI D3DXMatrixMultiply(D3DMATRIX *,const D3DMATRIX *,const D3DMATRIX *);
struct AnimationFogVector { float x,y,z,w; };
extern "C" AnimationFogVector *WINAPI D3DXVec3Transform(AnimationFogVector *,const CameraVector *,const D3DMATRIX *);
float __stdcall AnimationDistanceSquareRoot(float value);

namespace
{
struct Mode7VmView
{
    unsigned char unknown000[0x24];
    CameraVector rotation;
    unsigned char unknown030[0x304-0x30];
    D3DMATRIX baseMatrix,worldMatrix;
    unsigned char unknown384[0x3c4-0x384];
    unsigned int color,color2;
    unsigned char unknown3cc[0x444-0x3cc];
    CameraVector offset;
};
struct Mode7WorldVertex { CameraVector position;float u,v; };
struct Mode7ManagerView
{
    unsigned char unknown000[0x4bd140];
    D3DMATRIX worldMatrix;
    unsigned char unknown4bd180[0x4bd658-0x4bd180];
    Mode7WorldVertex vertices[4];
};
struct Mode7CameraView
{
    CameraVector position;
    unsigned char unknown00c[0xfc-0xc];
    float fadeBegin,fadeReference,blue,green,red;
    unsigned int unknown110,fogColor;
};
typedef char Mode7MatrixOffset[(offsetof(Mode7VmView,worldMatrix)==0x344)?1:-1];
typedef char Mode7VerticesOffset[(offsetof(Mode7ManagerView,vertices)==0x4bd658)?1:-1];
typedef char Mode7FogColorOffset[(offsetof(Mode7CameraView,fogColor)==0x114)?1:-1];
}

int __stdcall BuildAnimationWorldMatrix(AnimationManagerView *manager,CreatedAnimationVmView *vm)
{
    Mode7VmView *data=reinterpret_cast<Mode7VmView *>(vm);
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
    world._41=vm->position.x+vm->origin.x+data->offset.x+world._41;
    world._42=vm->position.y+vm->origin.y+data->offset.y+world._42;
    world._43=vm->position.z+vm->origin.z+data->offset.z;
    reinterpret_cast<Mode7ManagerView *>(manager)->worldMatrix=world;
    return 0;
}

int __stdcall DrawAnimationMode7(AnimationManagerView *manager,CreatedAnimationVmView *vm)
{
    BuildAnimationWorldMatrix(manager,vm);
    Mode7VmView *data=reinterpret_cast<Mode7VmView *>(vm);
    Mode7ManagerView *state=reinterpret_cast<Mode7ManagerView *>(manager);
    Mode7CameraView *camera=reinterpret_cast<Mode7CameraView *>(g_CurrentRuntimeCamera);
    Mode7CameraView *fog=reinterpret_cast<Mode7CameraView *>(&g_RuntimeCamera3D);
    float span=camera->fadeBegin-camera->fadeReference;
    unsigned int color=(vm->flags&0x30000)?data->color2:data->color;
    AnimationFogVector transformed[4];
    for (int i=0;i<4;++i)
    {
        D3DXVec3Transform(&transformed[i],&state->vertices[i].position,&state->worldMatrix);
        CameraVector delta;
        delta.x=transformed[i].x-fog->position.x;
        delta.y=transformed[i].y-fog->position.y;
        delta.z=transformed[i].z-fog->position.z;
        float squared=(delta.x*delta.x+delta.y*delta.y)+delta.z*delta.z;
        float distance=AnimationDistanceSquareRoot(squared);
        unsigned int result=color;
        if (distance>fog->fadeBegin)
        {
            float factor=(fog->fadeBegin-distance)/span;
            if (factor>=1)
            {
                result=reinterpret_cast<Mode7CameraView *>(g_CurrentRuntimeCamera)->fogColor;
                result=(result&0xffffffu)|(color&0xff000000u);
            }
            else
            {
                unsigned char *channels=reinterpret_cast<unsigned char *>(&result);
                channels[0]=static_cast<unsigned char>(channels[0]-static_cast<int>((static_cast<double>(channels[0])-fog->blue)*factor));
                channels[1]=static_cast<unsigned char>(channels[1]-static_cast<int>((static_cast<double>(channels[1])-fog->green)*factor));
                channels[2]=static_cast<unsigned char>(channels[2]-static_cast<int>((static_cast<double>(channels[2])-fog->red)*factor));
            }
        }
        g_DebugTextQuad.vertices[i].color=result;
    }
    int result=DrawDebugTextVm(manager,vm,2);
    g_DebugTextQuad.vertices[3].rhw=1;
    g_DebugTextQuad.vertices[2].rhw=1;
    g_DebugTextQuad.vertices[1].rhw=1;
    g_DebugTextQuad.vertices[0].rhw=1;
    return result;
}
