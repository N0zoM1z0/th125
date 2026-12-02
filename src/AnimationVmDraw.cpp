#include "AnimationVmDraw.hpp"
#include "AnimationQuadSubmission.hpp"
#include "MainRuntime.hpp"

// Ordinary source interfaces for the renderer's private native conventions.
int __stdcall DrawAnimationMode0(AnimationManagerView *,CreatedAnimationVmView *);
int __stdcall DrawAnimationMode1(AnimationManagerView *,CreatedAnimationVmView *);
int __stdcall DrawAnimationMode2(AnimationManagerView *,CreatedAnimationVmView *);
int __stdcall DrawAnimationMode3(AnimationManagerView *,CreatedAnimationVmView *);
int __stdcall DrawAnimationMode4(AnimationManagerView *,CreatedAnimationVmView *);
int __stdcall DrawAnimationMode5(AnimationManagerView *,CreatedAnimationVmView *);
int __stdcall DrawAnimationMode6(AnimationManagerView *,CreatedAnimationVmView *);
int __stdcall DrawAnimationMode7(AnimationManagerView *,CreatedAnimationVmView *);
int __stdcall DrawAnimationMode8(AnimationManagerView *,CreatedAnimationVmView *);
int __stdcall DrawAnimationVertexStrip(CreatedAnimationVmView *,AnimationManagerView *,void *,unsigned int);
int __stdcall DrawAnimationVertexFan(CreatedAnimationVmView *,AnimationManagerView *,void *,unsigned int);
void __stdcall BeginAnimationCameraMode(MainRuntimeView *);
void __stdcall EndAnimationCameraMode(MainRuntimeView *);
CameraVector *__stdcall AnimationRenderPosition(CameraVector *,CreatedAnimationVmView *);
void __stdcall DrawAnimationShape14(AnimationManagerView *,float,float,float,float,float,unsigned int);
void __stdcall DrawAnimationShape18(AnimationManagerView *,float,float,float,float,float,unsigned int,unsigned int);
void __stdcall DrawAnimationShape19(AnimationManagerView *,float,float,float,float,float,unsigned int);
void __stdcall DrawAnimationShape20(AnimationManagerView *,float,float,float,float,float,unsigned int,unsigned int);
void __stdcall DrawAnimationShape15(AnimationManagerView *,float,float,float,float,unsigned int,unsigned int,unsigned int);
void __stdcall DrawAnimationShape16(AnimationManagerView *,float,float,float,float,unsigned int,unsigned int);

namespace
{
struct AnimationRenderVmView
{
    unsigned char unknown000[0x2c];
    float angle;
    unsigned char unknown030[0x60-0x30];
    float width, height;
    unsigned char unknown068[0x3c4-0x68];
    unsigned int color, color2;
    unsigned char unknown3cc[0x404-0x3cc];
    unsigned int vertexCount;
};
typedef char AnimationRenderCountOffset[(offsetof(AnimationRenderVmView,vertexCount)==0x404)?1:-1];
static __forceinline bool HasAnimationAlpha(AnimationRenderVmView *vm)
{
    return (vm->color>>24) || (vm->color2>>24);
}
static __forceinline unsigned int AnimationRenderMode(CreatedAnimationVmView *vm)
{
    return (vm->flags>>24)&31;
}
}

int __stdcall RenderAnimationVm(CreatedAnimationVmView *vm,AnimationManagerView *manager)
{
    unsigned int flags=vm->flags;
    if (!(flags&1) || !(flags&2) || (flags&0x20000000)) return -1;
    AnimationRenderVmView *data=reinterpret_cast<AnimationRenderVmView *>(vm);
    switch ((flags>>24)&31)
    {
    case 0:
        if (!HasAnimationAlpha(data)) return -1;
        return DrawAnimationMode0(manager,vm);
    case 1:
        if (!HasAnimationAlpha(data)) return -1;
        return DrawAnimationMode1(manager,vm);
    case 2:
        if (!HasAnimationAlpha(data)) return -1;
        return DrawAnimationMode2(manager,vm);
    case 3:
        if (!HasAnimationAlpha(data)) return -1;
        return DrawAnimationMode3(manager,vm);
    case 4:
        if (!HasAnimationAlpha(data)) return -1;
        return DrawAnimationMode4(manager,vm);
    case 5:
        if (!HasAnimationAlpha(data)) return -1;
        return DrawAnimationMode5(manager,vm);
    case 6:
        if (!HasAnimationAlpha(data)) return -1;
        return DrawAnimationMode6(manager,vm);
    case 7:
        if (!HasAnimationAlpha(data)) return -1;
        return DrawAnimationMode7(manager,vm);
    case 8:
        if (!HasAnimationAlpha(data)) return -1;
        return DrawAnimationMode8(manager,vm);
    case 17:
        if (!HasAnimationAlpha(data)) return -1;
        BeginAnimationCameraMode(&g_MainRuntime);
        DrawAnimationMode8(manager,vm);
        EndAnimationCameraMode(&g_MainRuntime);
        return 0;
    case 9:
    case 12:
    case 13:
        return DrawAnimationVertexStrip(vm,manager,vm->ownedBuffer,data->vertexCount*2);
    case 11:
        return DrawAnimationVertexFan(vm,manager,vm->ownedBuffer,data->vertexCount*2);
    case 14:
    case 18:
    case 19:
    case 20:
        {
            float angle=data->angle;
            float width=data->width*vm->scale040[0];
            float height=data->height*vm->scale040[1];
            CameraVector position;
            AnimationRenderPosition(&position,vm);
            if (vm->parent && !(vm->flags2&0x100))
            {
                CameraVector parentPosition;
                AnimationRenderPosition(&parentPosition,vm->parent);
                position.x=parentPosition.x+position.x;
                position.y=parentPosition.y+position.y;
                CreatedAnimationVmView *parent=vm->parent;
                width=parent->scale040[0]*width;
                height=parent->scale040[1]*height;
                angle=reinterpret_cast<AnimationRenderVmView *>(parent)->angle+angle;
            }
            ApplyAnimationQuadState(manager,vm);
            switch (AnimationRenderMode(vm))
            {
            case 14: DrawAnimationShape14(manager,position.x,position.y,width,height,angle,data->color); break;
            case 18: DrawAnimationShape18(manager,position.x,position.y,width,height,angle,data->color,data->color2); break;
            case 19: DrawAnimationShape19(manager,position.x,position.y,width,height,angle,data->color); break;
            case 20: DrawAnimationShape20(manager,position.x,position.y,width,height,angle,data->color,data->color2); break;
            }
        }
        break;
    case 15:
    case 16:
        {
            float angle=data->angle;
            float width=data->width*vm->scale040[0];
            CameraVector position;
            AnimationRenderPosition(&position,vm);
            if (vm->parent && !(vm->flags2&0x100))
            {
                CameraVector parentPosition;
                AnimationRenderPosition(&parentPosition,vm->parent);
                position.x=parentPosition.x+position.x;
                position.y=parentPosition.y+position.y;
                width=vm->parent->scale040[0]*width;
                angle=reinterpret_cast<AnimationRenderVmView *>(vm->parent)->angle+angle;
            }
            ApplyAnimationQuadState(manager,vm);
            switch (AnimationRenderMode(vm))
            {
            case 15: DrawAnimationShape15(manager,position.x,position.y,width,angle,data->vertexCount,data->color,data->color2); break;
            case 16: DrawAnimationShape16(manager,position.x,position.y,width,angle,data->vertexCount,data->color); break;
            }
        }
        break;
    }
    return 0;
}
