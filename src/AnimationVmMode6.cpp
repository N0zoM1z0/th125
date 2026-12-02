#include "AnimationVmMode6.hpp"
#include "AnimationQuadDraw.hpp"
#include "RuntimeCamera.hpp"

// Ordinary source interfaces for native private calling conventions.
int __stdcall ProjectAnimationVmQuad(CreatedAnimationVmView *vm);
float __stdcall AnimationDistanceSquareRoot(float value);
unsigned char __stdcall ModulateAnimationChannel(unsigned char value,unsigned char factor);

namespace
{
struct Mode6VmView
{
    unsigned char unknown000[0x3c4];
    unsigned int color, color2;
    unsigned char unknown3cc[0x444-0x3cc];
    CameraVector offset;
};
struct Mode6ManagerView
{
    unsigned char unknown000[0x897310];
    unsigned char blue, green, red, alpha;
    int modulateColor;
};
struct Mode6CameraView
{
    CameraVector position;
    unsigned char unknown00c[0xfc-0xc];
    float fadeBegin, fadeReference, blue, green, red;
};
typedef char Mode6CameraFadeOffset[(offsetof(Mode6CameraView,fadeBegin)==0xfc)?1:-1];
static __forceinline unsigned int ModulateMode6Color(unsigned int color,Mode6ManagerView *manager)
{
    unsigned char *channels=reinterpret_cast<unsigned char *>(&color);
    channels[2]=ModulateAnimationChannel(channels[2],manager->red);
    channels[1]=ModulateAnimationChannel(channels[1],manager->green);
    channels[0]=ModulateAnimationChannel(channels[0],manager->blue);
    channels[3]=ModulateAnimationChannel(channels[3],manager->alpha);
    return color;
}
static __forceinline unsigned int FadeMode6Color(unsigned int color,float factor,int blue,int green,int red)
{
    unsigned char *channels=reinterpret_cast<unsigned char *>(&color);
    channels[0]=static_cast<unsigned char>(channels[0]-static_cast<int>((static_cast<int>(channels[0])-blue)*static_cast<double>(factor)));
    channels[1]=static_cast<unsigned char>(channels[1]-static_cast<int>((static_cast<int>(channels[1])-green)*static_cast<double>(factor)));
    channels[2]=static_cast<unsigned char>(channels[2]-static_cast<int>((static_cast<int>(channels[2])-red)*static_cast<double>(factor)));
    channels[3]=static_cast<unsigned char>(static_cast<int>((1.0-static_cast<double>(factor))*channels[3]));
    return color;
}
}

int __stdcall DrawAnimationMode6(AnimationManagerView *manager,CreatedAnimationVmView *vm)
{
    if (ProjectAnimationVmQuad(vm)) return -1;
    Mode6VmView *data=reinterpret_cast<Mode6VmView *>(vm);
    Mode6ManagerView *state=reinterpret_cast<Mode6ManagerView *>(manager);
    Mode6CameraView *camera=reinterpret_cast<Mode6CameraView *>(g_CurrentRuntimeCamera);
    Mode6CameraView *fog=reinterpret_cast<Mode6CameraView *>(&g_RuntimeCamera3D);
    float span=camera->fadeBegin-camera->fadeReference;
    CameraVector position;
    position.x=vm->position.x+vm->origin.x;
    position.y=vm->position.y+vm->origin.y;
    position.z=vm->position.z+vm->origin.z;
    position.x=data->offset.x+position.x;
    position.y=data->offset.y+position.y;
    position.z=data->offset.z+position.z;
    CameraVector delta;
    delta.x=position.x-camera->position.x;
    delta.y=position.y-camera->position.y;
    delta.z=position.z-camera->position.z;
    float squared=(delta.x*delta.x+delta.y*delta.y)+delta.z*delta.z;
    float distance=AnimationDistanceSquareRoot(squared);
    unsigned int mode=(vm->flags>>16)&3;
    switch (mode)
    {
    case 0:
    case 1:
        {
            unsigned int color=mode==0?data->color:data->color2;
            if (state->modulateColor) color=ModulateMode6Color(color,state);
            if (distance>fog->fadeBegin)
            {
                float factor=(fog->fadeBegin-distance)/span;
                if (factor>=1) return -1;
                int blue=static_cast<int>(fog->blue),green=static_cast<int>(fog->green),red=static_cast<int>(fog->red);
                color=FadeMode6Color(color,factor,blue,green,red);
            }
            g_DebugTextQuad.vertices[0].color=color;
            g_DebugTextQuad.vertices[2].color=color;
            g_DebugTextQuad.vertices[3].color=color;
            g_DebugTextQuad.vertices[1].color=color;
        }
        break;
    case 2:
    case 3:
        {
            unsigned int first=data->color,second=data->color2;
            if (state->modulateColor)
            {
                first=ModulateMode6Color(first,state);
                second=ModulateMode6Color(second,state);
            }
            if (distance>fog->fadeBegin)
            {
                float factor=(fog->fadeBegin-distance)/span;
                if (factor>=1) return -1;
                int blue=static_cast<int>(fog->blue),green=static_cast<int>(fog->green),red=static_cast<int>(fog->red);
                first=FadeMode6Color(first,factor,blue,green,red);
                second=FadeMode6Color(second,factor,blue,green,red);
            }
            g_DebugTextQuad.vertices[0].color=first;
            g_DebugTextQuad.vertices[3].color=second;
            if (((vm->flags>>16)&3)==2)
            {
                g_DebugTextQuad.vertices[2].color=first;
                g_DebugTextQuad.vertices[1].color=second;
            }
            else
            {
                g_DebugTextQuad.vertices[2].color=second;
                g_DebugTextQuad.vertices[1].color=first;
            }
        }
        break;
    }
    return DrawDebugTextVm(manager,vm,2);
}
