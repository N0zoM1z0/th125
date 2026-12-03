#include "CurvedLaserDraw.hpp"
#include "AnimationQuad.hpp"
#include "AnimationVertexDraw.hpp"
#include "AnimationVmDraw.hpp"
#include "AngleMath.hpp"

void __stdcall WriteLaserRibbonPolar(CameraVector *position,float angle,float magnitude);

struct CurvedLaserPointView
{
    CameraVector position;
    unsigned char unknown00c[12];
    float angle;
    unsigned char unknown01c[4];
};
struct CurvedLaserDrawView
{
    unsigned char unknown000[0x40];
    int headThreshold;
    unsigned char unknown044[0x464-0x44];
    float width;
    unsigned char unknown468[8];
    int pointCount;
    unsigned char unknown474[0x63c-0x474];
    CreatedAnimationVmView body,head;
    CurvedLaserPointView *points;
    DebugTextVertexView *vertices;
};
typedef char CurvedLaserPointSize[(sizeof(CurvedLaserPointView)==32)?1:-1];
typedef char CurvedLaserBodyOffset[(offsetof(CurvedLaserDrawView,body)==0x63c)?1:-1];
typedef char CurvedLaserHeadOffset[(offsetof(CurvedLaserDrawView,head)==0xaf8)?1:-1];
typedef char CurvedLaserPointsOffset[(offsetof(CurvedLaserDrawView,points)==0xfb4)?1:-1];

namespace
{
const double kRibbonHalfPi=static_cast<double>(1.57079632679489661923f);
const double kRibbonPi=static_cast<double>(3.14159265358979323846f);
const double kRibbonTwoPi=static_cast<double>(6.28318530717958647692f);
static __forceinline float RibbonNormalAngle(CurvedLaserPointView *point,int index,bool opposite)
{
    float angle=static_cast<float>(opposite?point->angle-kRibbonHalfPi:point->angle+kRibbonHalfPi);
    if (index)
    {
        float current=NormalizeAngle(angle);
        float previous=static_cast<float>(opposite?point[-1].angle-kRibbonHalfPi:point[-1].angle+kRibbonHalfPi);
        previous=NormalizeAngle(previous);
        float difference;
        if (static_cast<double>(previous)-current>kRibbonPi)
            difference=static_cast<float>(previous-(current+kRibbonTwoPi));
        else if (static_cast<double>(current)-previous>kRibbonPi)
            difference=static_cast<float>(previous-(current-kRibbonTwoPi));
        else difference=previous-current;
        float half=static_cast<float>(NormalizeAngle(difference)*0.5);
        half=NormalizeAngle(half);
        angle=half+current;
    }
    return NormalizeAngle(angle);
}
}

int __stdcall DrawCurvedLaserRibbon(CurvedLaserDrawView *laser)
{
    float u=0;
    CurvedLaserPointView *point=laser->points;
    DebugTextVertexView *vertex=laser->vertices;
    for (int i=0;i<laser->pointCount;++i)
    {
        vertex[0].color=0xffffffff;
        vertex[0].rhw=1;
        vertex[0].u=u;
        vertex[0].v=*reinterpret_cast<float *>(reinterpret_cast<unsigned char *>(&laser->body)+0x88);
        float angle=RibbonNormalAngle(point,i,false);
        float magnitude=static_cast<float>(laser->width*0.5);
        WriteLaserRibbonPolar(&vertex[0].position,angle,magnitude);
        vertex[0].position.x=point->position.x+vertex[0].position.x;
        vertex[0].position.y=point->position.y+vertex[0].position.y;
        vertex[0].position.x=static_cast<float>(vertex[0].position.x+128.0+192.0);
        vertex[0].position.y=static_cast<float>(vertex[0].position.y+16.0);
        vertex[0].position.z=0;
        vertex[1].color=0xffffffff;
        vertex[1].rhw=1;
        vertex[1].u=u;
        vertex[1].v=*reinterpret_cast<float *>(reinterpret_cast<unsigned char *>(&laser->body)+0x98);
        angle=RibbonNormalAngle(point,i,true);
        magnitude=static_cast<float>(laser->width*0.5);
        WriteLaserRibbonPolar(&vertex[1].position,angle,magnitude);
        vertex[1].position.x=point->position.x+vertex[1].position.x;
        vertex[1].position.y=point->position.y+vertex[1].position.y;
        vertex[1].position.x=static_cast<float>(vertex[1].position.x+128.0+192.0);
        vertex[1].position.y=static_cast<float>(vertex[1].position.y+16.0);
        vertex[1].position.z=0;
        u=static_cast<float>(1.0/(laser->pointCount-1)+u);
        ++point;
        vertex+=2;
    }
    DrawAnimationVertexStrip(&laser->body,g_AnimationManager,laser->vertices,static_cast<unsigned int>(laser->pointCount)*2);
    if (laser->pointCount>=laser->headThreshold)
    {
        CurvedLaserPointView *last=laser->points+laser->pointCount-1;
        AnimationManagerView *manager=g_AnimationManager;
        laser->head.position.x=static_cast<float>(last->position.x+128.0+192.0);
        laser->head.position.y=static_cast<float>(last->position.y+16.0);
        laser->head.position.z=last->position.z;
        RenderAnimationVm(&laser->head,manager);
    }
    return 0;
}
