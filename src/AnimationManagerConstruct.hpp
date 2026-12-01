#pragma once
#include "AnimationVmRemoval.hpp"
#include "CallbackTask.hpp"

struct AnimationQuadVertexView
{
    float x, y, z, rhw, u, v;
};
struct AnimationColoredQuadVertexView
{
    float x, y, z, rhw;
    unsigned int color;
    float u, v;
};

extern AnimationQuadVertexView g_AnimationQuad[4];
extern AnimationColoredQuadVertexView g_AnimationColoredQuad[4];

// Public callback entries; remaining bodies and nominal API are open.
int __fastcall AnimationManagerTickActive(void *manager);
int __fastcall AnimationManagerTickSecondary(void *manager);
int __fastcall AnimationManagerDraw00(void *manager);
int __fastcall AnimationManagerDraw01(void *manager);
int __fastcall AnimationManagerDraw02(void *manager);
int __fastcall AnimationManagerDraw03(void *manager);
int __fastcall AnimationManagerDraw04(void *manager);
int __fastcall AnimationManagerDraw05(void *manager);
int __fastcall AnimationManagerDraw06(void *manager);
int __fastcall AnimationManagerDraw07(void *manager);
int __fastcall AnimationManagerDraw08(void *manager);
int __fastcall AnimationManagerDraw09(void *manager);
int __fastcall AnimationManagerDraw10(void *manager);
int __fastcall AnimationManagerDraw11(void *manager);
int __fastcall AnimationManagerDraw12(void *manager);
int __fastcall AnimationManagerDraw13(void *manager);
int __fastcall AnimationManagerDraw14(void *manager);
int __fastcall AnimationManagerDraw15(void *manager);
int __fastcall AnimationManagerDraw16(void *manager);
int __fastcall AnimationManagerDraw17(void *manager);
int __fastcall AnimationManagerDraw18(void *manager);
int __fastcall AnimationManagerDraw19(void *manager);
int __fastcall AnimationManagerDraw20(void *manager);
int __fastcall AnimationManagerDraw21(void *manager);
int __fastcall AnimationManagerDraw22(void *manager);
int __fastcall AnimationManagerDraw23(void *manager);
int __fastcall AnimationManagerDraw24(void *manager);
int __fastcall AnimationManagerDraw25(void *manager);
int __fastcall AnimationManagerDraw26(void *manager);
int __fastcall AnimationManagerDraw31(void *manager);
int __fastcall AnimationManagerDraw32(void *manager);

typedef char AnimationQuadVertexSize[(sizeof(AnimationQuadVertexView) == 24) ? 1 : -1];
typedef char AnimationColoredQuadVertexSize[(sizeof(AnimationColoredQuadVertexView) == 28) ? 1 : -1];
