#include "AnimationQuadDraw.hpp"
#include "AnimationBatchRendering.hpp"
#include "RuntimeCamera.hpp"
#include "MainRuntime.hpp"
#include <float.h>
#include <math.h>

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

// Ordinary interfaces for the actual state and batch-append dependencies.
void __stdcall ApplyAnimationQuadState(AnimationManagerView *manager, CreatedAnimationVmView *vm);
void __stdcall AppendAnimationQuad(AnimationManagerView *manager, const DebugTextQuadView *quad);

// Finite-value implementation of the observed current-mode FRNDINT operation.
// Its C++ lowering is provisional; no x87 register contract is imposed.
float RoundAnimationCoordinate(float value)
{
    if (!_finite(value) || fabsf(value) >= 8388608.0f) return value;
    double rounded;
    switch (_controlfp(0, 0) & _MCW_RC)
    {
    case _RC_DOWN: rounded = floor(value); break;
    case _RC_UP: rounded = ceil(value); break;
    case _RC_CHOP: rounded = value < 0.0f ? ceil(value) : floor(value); break;
    default:
        rounded = floor(value);
        double fraction = static_cast<double>(value) - rounded;
        if (fraction > 0.5 || (fraction == 0.5 && fmod(rounded, 2.0) != 0.0))
            rounded += 1.0;
    }
    return rounded == 0.0 ? static_cast<float>(_copysign(0.0, value)) : static_cast<float>(rounded);
}

unsigned char __stdcall ModulateAnimationChannel(unsigned char value, unsigned char factor)
{
    unsigned int result = (static_cast<unsigned int>(value) * factor) >> 7;
    return static_cast<unsigned char>(result < 256 ? result : 255);
}

__forceinline void ModulateAnimationColor(unsigned int &color, AnimationQuadDrawManagerView *manager)
{
    unsigned char *channels = reinterpret_cast<unsigned char *>(&color);
    channels[2] = ModulateAnimationChannel(channels[2], manager->red);
    channels[1] = ModulateAnimationChannel(channels[1], manager->green);
    channels[0] = ModulateAnimationChannel(channels[0], manager->blue);
    channels[3] = ModulateAnimationChannel(channels[3], manager->alpha);
}

int __stdcall DrawDebugTextVm(AnimationManagerView *manager,
    CreatedAnimationVmView *vm, unsigned char mode)
{
    AnimationQuadDrawManagerView *draw = reinterpret_cast<AnimationQuadDrawManagerView *>(manager);
    AnimationQuadDrawVmView *data = reinterpret_cast<AnimationQuadDrawVmView *>(vm);
    g_DebugTextQuad.vertices[0].position.x += draw->offsetX;
    g_DebugTextQuad.vertices[0].position.y = draw->offsetY + g_DebugTextQuad.vertices[0].position.y;
    g_DebugTextQuad.vertices[1].position.x += draw->offsetX;
    g_DebugTextQuad.vertices[1].position.y = draw->offsetY + g_DebugTextQuad.vertices[1].position.y;
    g_DebugTextQuad.vertices[2].position.x += draw->offsetX;
    g_DebugTextQuad.vertices[2].position.y = draw->offsetY + g_DebugTextQuad.vertices[2].position.y;
    g_DebugTextQuad.vertices[3].position.x += draw->offsetX;
    g_DebugTextQuad.vertices[3].position.y = draw->offsetY + g_DebugTextQuad.vertices[3].position.y;
    if (mode & 1)
    {
        float left = RoundAnimationCoordinate(g_DebugTextQuad.vertices[0].position.x) - 0.5f;
        float right = RoundAnimationCoordinate(g_DebugTextQuad.vertices[1].position.x) - 0.5f;
        float top = RoundAnimationCoordinate(g_DebugTextQuad.vertices[0].position.y) - 0.5f;
        float bottom = RoundAnimationCoordinate(g_DebugTextQuad.vertices[2].position.y) - 0.5f;
        g_DebugTextQuad.vertices[2].position.y = g_DebugTextQuad.vertices[3].position.y = bottom;
        g_DebugTextQuad.vertices[0].position.y = g_DebugTextQuad.vertices[1].position.y = top;
        g_DebugTextQuad.vertices[1].position.x = g_DebugTextQuad.vertices[3].position.x = right;
        g_DebugTextQuad.vertices[0].position.x = g_DebugTextQuad.vertices[2].position.x = left;
    }
    data->corners[0] = g_DebugTextQuad.vertices[0].position;
    data->corners[1] = g_DebugTextQuad.vertices[1].position;
    data->corners[2] = g_DebugTextQuad.vertices[2].position;
    data->corners[3] = g_DebugTextQuad.vertices[3].position;
    g_DebugTextQuad.vertices[0].u = data->u0 + data->offsetU;
    g_DebugTextQuad.vertices[0].v = data->v0 + data->offsetV;
    g_DebugTextQuad.vertices[1].u = data->u0 + data->offsetU + (data->u1 - data->u0) * data->repeatX;
    g_DebugTextQuad.vertices[1].v = data->v1 + data->offsetV;
    g_DebugTextQuad.vertices[2].u = data->offsetU + data->u2;
    g_DebugTextQuad.vertices[2].v = data->v0 + data->offsetV + (data->v2 - data->v0) * data->repeatY;
    g_DebugTextQuad.vertices[3].u = data->offsetU + data->u2 + (data->u3 - data->u2) * data->repeatX;
    g_DebugTextQuad.vertices[3].v = data->v1 + data->offsetV + (data->v3 - data->v1) * data->repeatY;

    float maxX = g_DebugTextQuad.vertices[1].position.x < g_DebugTextQuad.vertices[0].position.x ?
        g_DebugTextQuad.vertices[0].position.x : g_DebugTextQuad.vertices[1].position.x;
    if (maxX < g_DebugTextQuad.vertices[2].position.x) maxX = g_DebugTextQuad.vertices[2].position.x;
    if (maxX < g_DebugTextQuad.vertices[3].position.x) maxX = g_DebugTextQuad.vertices[3].position.x;
    float maxY = g_DebugTextQuad.vertices[0].position.y <= g_DebugTextQuad.vertices[1].position.y ?
        g_DebugTextQuad.vertices[1].position.y : g_DebugTextQuad.vertices[0].position.y;
    if (maxY < g_DebugTextQuad.vertices[2].position.y) maxY = g_DebugTextQuad.vertices[2].position.y;
    if (maxY < g_DebugTextQuad.vertices[3].position.y) maxY = g_DebugTextQuad.vertices[3].position.y;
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
    if (static_cast<float>(g_CurrentRuntimeCamera->viewport.X + g_CurrentRuntimeCamera->viewport.Width) < minX) return 0;
    if (static_cast<float>(g_CurrentRuntimeCamera->viewport.Y + g_CurrentRuntimeCamera->viewport.Height) < minY) return 0;

    if (draw->texture != vm->sprite->texture)
    {
        draw->texture = vm->sprite->texture;
        reinterpret_cast<AnimationDrawBatchView *>(manager)->Flush();
        static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetTexture(0, draw->texture->texture);
    }
    if (draw->vertexMode != 1)
    {
        reinterpret_cast<AnimationDrawBatchView *>(manager)->Flush();
        draw->vertexMode = 1;
    }
    if (!(mode & 2))
    {
        unsigned int color, color2;
        unsigned short colorMode = vm->flagsHigh & 3;
        switch (colorMode)
        {
        case 0: case 1:
            color = colorMode == 0 ? data->color : data->color2;
            if (draw->modulateColor) ModulateAnimationColor(color, draw);
            g_DebugTextQuad.vertices[0].color = g_DebugTextQuad.vertices[1].color =
                g_DebugTextQuad.vertices[2].color = g_DebugTextQuad.vertices[3].color = color;
            break;
        case 2: case 3:
            color = data->color;
            color2 = data->color2;
            if (draw->modulateColor)
            {
                ModulateAnimationColor(color, draw);
                ModulateAnimationColor(color2, draw);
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
