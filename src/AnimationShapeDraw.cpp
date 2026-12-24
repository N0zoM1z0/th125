#include "AnimationShapeDraw.hpp"
#include "StageSceneRenderState.hpp"

// Non-exact. The target shares no floating-point product between the four
// corners. VC9 does that when __asm appears in the function body itself, so
// the FSINCOS block and the corner expressions are a macro: moving them into
// an inline function brings the common subexpressions back.

namespace
{
struct ShapeVertex
{
    float x, y, z, rhw;
    unsigned int color;
};
struct ShapeBatchView
{
    unsigned char unknown000[0xac];
    unsigned int drawCalls;
    unsigned char unknown0b0[0x4bd64a - 0xb0];
    unsigned char state64a;
    unsigned char unknown4bd64b[4];
    unsigned char textureStageMode;
    unsigned char unknown4bd650[0x88d6b8 - 0x4bd650];
    ShapeVertex *cursor;
};
typedef char ShapeVertexSize[(sizeof(ShapeVertex) == 20) ? 1 : -1];
typedef char ShapeStateOffset[(offsetof(ShapeBatchView, state64a) == 0x4bd64a) ? 1 : -1];
typedef char ShapeCursorOffset[(offsetof(ShapeBatchView, cursor) == 0x88d6b8) ? 1 : -1];

__forceinline ShapeBatchView *ShapeManager()
{
    return reinterpret_cast<ShapeBatchView *>(g_AnimationManager);
}

__forceinline void SubmitShape(ShapeBatchView *manager, D3DPRIMITIVETYPE type,
    unsigned int primitives, unsigned int vertexCount)
{
    State(D3DRS_ZWRITEENABLE, FALSE);
    if (ShapeManager()->textureStageMode)
    {
        Device()->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
        Device()->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
        ShapeManager()->textureStageMode = 0;
    }
    if (manager->state64a != 1)
    {
        Device()->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        Device()->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        manager->state64a = 1;
    }
    Device()->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE);
    Device()->DrawPrimitiveUP(type, primitives, manager->cursor, sizeof(ShapeVertex));
    manager->cursor += vertexCount;
    ++manager->drawCalls;
}
}

// Declares `vertices` and places the corners of a rectangle rotated about its
// centre, in strip order.
#define BUILD_ROTATED_RECTANGLE(batch)                                      \
    float turn = angle;                                                     \
    float sine = 0.0f, cosine = 1.0f;                                       \
    ShapeVertex *vertices = batch->cursor;                                  \
    if (turn != 0.0f)                                                       \
    {                                                                       \
        __asm { fld turn }                                                  \
        __asm { fsincos }                                                   \
        __asm { fstp cosine }                                               \
        __asm { fstp sine }                                                 \
    }                                                                       \
    width = static_cast<float>(width * 0.5);                                \
    height = static_cast<float>(height * 0.5);                              \
    vertices[0].x = x + (width * cosine - height * sine);                   \
    vertices[0].y = cosine * height + sine * width + y;                     \
    vertices[0].z = 0;                                                      \
    vertices[1].x = x - (sine * height + cosine * width);                   \
    vertices[1].y = y + (cosine * height - sine * width);                   \
    vertices[1].z = 0;                                                      \
    vertices[2].x = sine * height + cosine * width + x;                     \
    vertices[2].y = (sine * width - cosine * height) + y;                   \
    vertices[2].z = 0;                                                      \
    vertices[3].x = (sine * height - cosine * width) + x;                   \
    vertices[3].y = y - (sine * width + cosine * height);                   \
    vertices[3].z = 0

int __stdcall DrawAnimationShape14(AnimationManagerView *manager, float x, float y,
    float width, float height, float angle, unsigned int color)
{
    ShapeBatchView *batch = reinterpret_cast<ShapeBatchView *>(manager);
    BUILD_ROTATED_RECTANGLE(batch);
    vertices[0].color = vertices[1].color = vertices[2].color = vertices[3].color = color;
    vertices[0].rhw = vertices[1].rhw = vertices[2].rhw = vertices[3].rhw = 1;
    SubmitShape(batch, D3DPT_TRIANGLESTRIP, 2, 4);
    return 0;
}

int __stdcall DrawAnimationShape18(AnimationManagerView *manager, float x, float y,
    float width, float height, float angle, unsigned int color, unsigned int color2)
{
    ShapeBatchView *batch = reinterpret_cast<ShapeBatchView *>(manager);
    BUILD_ROTATED_RECTANGLE(batch);
    vertices[0].color = vertices[2].color = color;
    vertices[1].color = vertices[3].color = color2;
    vertices[0].rhw = vertices[1].rhw = vertices[2].rhw = vertices[3].rhw = 1;
    SubmitShape(batch, D3DPT_TRIANGLESTRIP, 2, 4);
    return 0;
}
