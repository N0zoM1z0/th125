#include "AnimationQuadDraw.hpp"
#include "AnimationBatchRendering.hpp"
#include "AnimationQuadSubmission.hpp"
#include "RuntimeCamera.hpp"
#include "MainRuntime.hpp"

struct AnimationQuadDrawVmView
{
    unsigned char unknown000[0x58];
    float repeatX, repeatY;
    unsigned char unknown060[8];
    float offsetU, offsetV;
    unsigned char unknown070[0x84 - 0x70];
    float u0, v0, u1, v1, u2, v2, u3, v3;
    unsigned char unknown0a4[0x3c4 - 0xa4];
    unsigned int color, color2;
    unsigned char unknown3cc[0x450 - 0x3cc];
    CameraVector corners[4];
};
struct AnimationQuadDrawManagerView
{
    unsigned char unknown000[0xb0];
    float offsetX, offsetY;
    unsigned char unknown0b8[0x4bd644 - 0xb8];
    AnimationDocumentTextureView *texture;
    unsigned char state648, state649, vertexMode;
    unsigned char unknown4bd64b[0x897310 - 0x4bd64b];
    unsigned char blue, green, red, alpha;
    int modulateColor;
};

extern const float g_DebugTextHalfPixel = 0.5f;
enum
{
    QuadVertexStride = sizeof(DebugTextVertexView),
    QuadPositionY = offsetof(DebugTextVertexView, position) + offsetof(CameraVector, y)
};

unsigned char __stdcall ModulateAnimationChannel(unsigned char value, unsigned char factor)
{
    unsigned int result = (static_cast<unsigned int>(value) * factor) >> 7;
    return static_cast<unsigned char>(result < 256 ? result : 255);
}

__forceinline void ModulateAnimationColor(unsigned int &color, AnimationQuadDrawManagerView *manager)
{
    unsigned char *channels = reinterpret_cast<unsigned char *>(&color);
    channels[2] = ModulateAnimationChannel(static_cast<unsigned char>(color >> 16), manager->red);
    channels[1] = ModulateAnimationChannel(channels[1], manager->green);
    channels[0] = ModulateAnimationChannel(channels[0], manager->blue);
    channels[3] = ModulateAnimationChannel(channels[3], manager->alpha);
}

// Only the second colour reads its red channel through the byte view.
__forceinline void ModulateSecondAnimationColor(unsigned int &color, AnimationQuadDrawManagerView *manager)
{
    unsigned char *channels = reinterpret_cast<unsigned char *>(&color);
    channels[2] = ModulateAnimationChannel(channels[2], manager->red);
    channels[1] = ModulateAnimationChannel(channels[1], manager->green);
    channels[0] = ModulateAnimationChannel(channels[0], manager->blue);
    channels[3] = ModulateAnimationChannel(channels[3], manager->alpha);
}

// The native code reaches the manager and VM through these on every use; a
// local alias pointer changes the order of all of its x87 additions.
static __forceinline AnimationQuadDrawManagerView *DrawState(AnimationManagerView *manager)
{
    return reinterpret_cast<AnimationQuadDrawManagerView *>(manager);
}

static __forceinline AnimationQuadDrawVmView *DrawData(CreatedAnimationVmView *vm)
{
    return reinterpret_cast<AnimationQuadDrawVmView *>(vm);
}

int __stdcall DrawDebugTextVm(AnimationManagerView *manager,
    CreatedAnimationVmView *vm, int mode)
{
    g_DebugTextQuad.vertices[0].position.x = g_DebugTextQuad.vertices[0].position.x + DrawState(manager)->offsetX;
    g_DebugTextQuad.vertices[0].position.y = DrawState(manager)->offsetY + g_DebugTextQuad.vertices[0].position.y;
    g_DebugTextQuad.vertices[1].position.x = g_DebugTextQuad.vertices[1].position.x + DrawState(manager)->offsetX;
    g_DebugTextQuad.vertices[1].position.y = DrawState(manager)->offsetY + g_DebugTextQuad.vertices[1].position.y;
    g_DebugTextQuad.vertices[2].position.x = g_DebugTextQuad.vertices[2].position.x + DrawState(manager)->offsetX;
    g_DebugTextQuad.vertices[2].position.y = DrawState(manager)->offsetY + g_DebugTextQuad.vertices[2].position.y;
    g_DebugTextQuad.vertices[3].position.x = g_DebugTextQuad.vertices[3].position.x + DrawState(manager)->offsetX;
    g_DebugTextQuad.vertices[3].position.y = DrawState(manager)->offsetY + g_DebugTextQuad.vertices[3].position.y;
    if (mode & 1)
    {
        // Round the four rectangle edges under the active x87 control word.
        __asm {
            fld dword ptr g_DebugTextQuad
            frndint
            fsub g_DebugTextHalfPixel
            fld dword ptr [g_DebugTextQuad + QuadVertexStride]
            frndint
            fsub g_DebugTextHalfPixel
            fld dword ptr [g_DebugTextQuad + QuadPositionY]
            frndint
            fsub g_DebugTextHalfPixel
            fld dword ptr [g_DebugTextQuad + QuadVertexStride*2 + QuadPositionY]
            frndint
            fsub g_DebugTextHalfPixel
            fst dword ptr [g_DebugTextQuad + QuadVertexStride*2 + QuadPositionY]
            fstp dword ptr [g_DebugTextQuad + QuadVertexStride*3 + QuadPositionY]
            fst dword ptr [g_DebugTextQuad + QuadPositionY]
            fstp dword ptr [g_DebugTextQuad + QuadVertexStride + QuadPositionY]
            fst dword ptr [g_DebugTextQuad + QuadVertexStride]
            fstp dword ptr [g_DebugTextQuad + QuadVertexStride*3]
            fst dword ptr g_DebugTextQuad
            fstp dword ptr [g_DebugTextQuad + QuadVertexStride*2]
        }
    }
    DrawData(vm)->corners[0] = g_DebugTextQuad.vertices[0].position;
    DrawData(vm)->corners[1] = g_DebugTextQuad.vertices[1].position;
    DrawData(vm)->corners[2] = g_DebugTextQuad.vertices[2].position;
    DrawData(vm)->corners[3] = g_DebugTextQuad.vertices[3].position;
    g_DebugTextQuad.vertices[0].u = DrawData(vm)->u0 + DrawData(vm)->offsetU;
    g_DebugTextQuad.vertices[0].v = DrawData(vm)->v0 + DrawData(vm)->offsetV;
    g_DebugTextQuad.vertices[1].u = DrawData(vm)->u0 + DrawData(vm)->offsetU + (DrawData(vm)->u1 - DrawData(vm)->u0) * DrawData(vm)->repeatX;
    g_DebugTextQuad.vertices[1].v = DrawData(vm)->v1 + DrawData(vm)->offsetV;
    g_DebugTextQuad.vertices[2].u = DrawData(vm)->offsetU + DrawData(vm)->u2;
    g_DebugTextQuad.vertices[2].v = DrawData(vm)->v0 + DrawData(vm)->offsetV + (DrawData(vm)->v2 - DrawData(vm)->v0) * DrawData(vm)->repeatY;
    g_DebugTextQuad.vertices[3].u = DrawData(vm)->offsetU + DrawData(vm)->u2 + (DrawData(vm)->u3 - DrawData(vm)->u2) * DrawData(vm)->repeatX;
    g_DebugTextQuad.vertices[3].v = DrawData(vm)->v1 + DrawData(vm)->offsetV + (DrawData(vm)->v3 - DrawData(vm)->v1) * DrawData(vm)->repeatY;

    float maxX = g_DebugTextQuad.vertices[0].position.x > g_DebugTextQuad.vertices[1].position.x ?
        g_DebugTextQuad.vertices[0].position.x : g_DebugTextQuad.vertices[1].position.x;
    if (g_DebugTextQuad.vertices[2].position.x > maxX) maxX = g_DebugTextQuad.vertices[2].position.x;
    if (g_DebugTextQuad.vertices[3].position.x > maxX) maxX = g_DebugTextQuad.vertices[3].position.x;
    float maxY = g_DebugTextQuad.vertices[0].position.y > g_DebugTextQuad.vertices[1].position.y ?
        g_DebugTextQuad.vertices[0].position.y : g_DebugTextQuad.vertices[1].position.y;
    if (g_DebugTextQuad.vertices[2].position.y > maxY) maxY = g_DebugTextQuad.vertices[2].position.y;
    if (g_DebugTextQuad.vertices[3].position.y > maxY) maxY = g_DebugTextQuad.vertices[3].position.y;
    float minX = g_DebugTextQuad.vertices[0].position.x < g_DebugTextQuad.vertices[1].position.x ?
        g_DebugTextQuad.vertices[0].position.x : g_DebugTextQuad.vertices[1].position.x;
    if (g_DebugTextQuad.vertices[2].position.x < minX) minX = g_DebugTextQuad.vertices[2].position.x;
    if (g_DebugTextQuad.vertices[3].position.x < minX) minX = g_DebugTextQuad.vertices[3].position.x;
    float minY = g_DebugTextQuad.vertices[0].position.y < g_DebugTextQuad.vertices[1].position.y ?
        g_DebugTextQuad.vertices[0].position.y : g_DebugTextQuad.vertices[1].position.y;
    if (g_DebugTextQuad.vertices[2].position.y < minY) minY = g_DebugTextQuad.vertices[2].position.y;
    if (g_DebugTextQuad.vertices[3].position.y < minY) minY = g_DebugTextQuad.vertices[3].position.y;
    if (maxX < static_cast<float>(g_CurrentRuntimeCamera->viewport.X)) return 0;
    if (maxY < static_cast<float>(g_CurrentRuntimeCamera->viewport.Y)) return 0;
    if (minX > static_cast<float>(g_CurrentRuntimeCamera->viewport.X + g_CurrentRuntimeCamera->viewport.Width)) return 0;
    if (minY > static_cast<float>(g_CurrentRuntimeCamera->viewport.Y + g_CurrentRuntimeCamera->viewport.Height)) return 0;

    if (DrawState(manager)->texture != vm->sprite->texture)
    {
        DrawState(manager)->texture = vm->sprite->texture;
        reinterpret_cast<AnimationDrawBatchView *>(manager)->Flush();
        static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetTexture(0, DrawState(manager)->texture->texture);
    }
    if (DrawState(manager)->vertexMode != 1)
    {
        reinterpret_cast<AnimationDrawBatchView *>(manager)->Flush();
        DrawState(manager)->vertexMode = 1;
    }
    if (!(mode & 2))
    {
        unsigned int color, color2;
        int colorMode = (vm->flags >> 16) & 3;
        switch (colorMode)
        {
        case 0: case 1:
            color = colorMode == 0 ? DrawData(vm)->color : DrawData(vm)->color2;
            if (DrawState(manager)->modulateColor) ModulateAnimationColor(color, DrawState(manager));
            g_DebugTextQuad.vertices[2].color = color;
            g_DebugTextQuad.vertices[3].color = color;
            g_DebugTextQuad.vertices[1].color = color;
            g_DebugTextQuad.vertices[0].color = color;
            break;
        case 2: case 3:
            color = DrawData(vm)->color;
            color2 = DrawData(vm)->color2;
            if (DrawState(manager)->modulateColor)
            {
                ModulateAnimationColor(color, DrawState(manager));
                ModulateSecondAnimationColor(color2, DrawState(manager));
            }
            g_DebugTextQuad.vertices[3].color = color2;
            if (colorMode == 2)
            {
                g_DebugTextQuad.vertices[1].color = color2;
                g_DebugTextQuad.vertices[2].color = color;
            }
            else
            {
                g_DebugTextQuad.vertices[2].color = color2;
                g_DebugTextQuad.vertices[1].color = color;
            }
            g_DebugTextQuad.vertices[0].color = color;
            break;
        }
    }
    ApplyAnimationQuadState(manager, vm);
    AppendAnimationQuad(manager, &g_DebugTextQuad);
    return 0;
}
