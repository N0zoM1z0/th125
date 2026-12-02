#include "DebugTextRendering.hpp"
#include "AnimationVmSprite.hpp"
#include "AnimationRuntime.hpp"
#include <string.h>

struct DebugTextRenderManagerView
{
    unsigned char unknown000[0x14];
    CreatedAnimationVmView vm;
    unsigned char unknown4d0[0x1c834 - 0x4d0];
    int defaultAdvance;
    unsigned int unknown1c838;
    AnimationDocumentView *fontDocument;
};
struct DebugTextVmMetricsView
{
    unsigned char unknown000[0x60];
    float width, height;
};
struct DebugTextVertexView
{
    CameraVector position;
    float rhw;
    unsigned int color;
    float u, v;
};
struct DebugTextQuadView { DebugTextVertexView vertices[4]; };
extern DebugTextQuadView g_DebugTextQuad;

// Ordinary source interfaces; the two geometry/draw bodies remain open.
void __stdcall CalculateDebugTextQuad(CreatedAnimationVmView *vm,
    DebugTextVertexView *a, DebugTextVertexView *b, DebugTextVertexView *c,
    DebugTextVertexView *d);
void __stdcall DrawDebugTextVm(AnimationManagerView *manager,
    CreatedAnimationVmView *vm, int mode);

typedef char DebugTextRenderVmOffset[(offsetof(DebugTextRenderManagerView, vm) == 0x14) ? 1 : -1];
typedef char DebugTextRenderDocumentOffset[(offsetof(DebugTextRenderManagerView, fontDocument) == 0x1c83c) ? 1 : -1];
typedef char DebugTextVertexSize[(sizeof(DebugTextVertexView) == 0x1c) ? 1 : -1];

inline void DrawDebugGlyph(CreatedAnimationVmView *vm)
{
    CalculateDebugTextQuad(vm, &g_DebugTextQuad.vertices[0], &g_DebugTextQuad.vertices[1],
        &g_DebugTextQuad.vertices[2], &g_DebugTextQuad.vertices[3]);
    DrawDebugTextVm(g_AnimationManager, vm, 1);
}

void __stdcall RenderDebugTextEntry(DebugTextManagerView *manager, DebugTextEntryView *entry)
{
    if (entry->unknown148 && entry->time.current < static_cast<int>(entry->unknown148))
        return;
    int length = static_cast<int>(strlen(entry->text));
    DebugTextRenderManagerView *render = reinterpret_cast<DebugTextRenderManagerView *>(manager);
    CreatedAnimationVmView *vm = &render->vm;
    vm->flags = (vm->flags & 0xff5fffff) | 0x500001;
    vm->origin = entry->position;
    vm->scale040[0] = entry->unknown11c;
    vm->flags |= 8;
    vm->scale040[1] = entry->unknown120;
    vm->flags |= 8;
    vm->scaleX = vm->scaleY = 1.0f;
    float advance, lineHeight;
    switch (entry->flags)
    {
    case 1:
        vm->flags2 &= ~4u;
        advance = static_cast<float>(entry->unknown11c * 7.0);
        lineHeight = 9.0f;
        break;
    case 2:
        vm->flags2 &= ~4u;
        advance = static_cast<float>(entry->unknown11c * 7.0);
        lineHeight = 10.0f;
        break;
    case 3:
        vm->flags2 |= 4;
        advance = static_cast<float>(entry->unknown11c * 7.0);
        lineHeight = 10.0f;
        break;
    case 4:
        vm->flags2 &= ~4u;
        advance = static_cast<float>(entry->unknown11c * 12.0);
        lineHeight = 16.0f;
        break;
    case 5:
        vm->flags2 |= 4;
        advance = static_cast<float>(entry->unknown11c * 12.0);
        lineHeight = 16.0f;
        break;
    case 6:
        vm->flags2 &= ~4u;
        advance = static_cast<float>(entry->unknown11c * 9.0);
        lineHeight = 10.0f;
        break;
    case 7:
        vm->flags2 |= 4;
        advance = static_cast<float>(entry->unknown11c * 9.0);
        lineHeight = 10.0f;
        break;
    case 8:
        vm->flags2 &= ~4u;
        advance = static_cast<float>(entry->unknown11c * 8.0);
        lineHeight = 10.0f;
        break;
    case 9:
        vm->flags2 |= 4;
        advance = static_cast<float>(entry->unknown11c * 8.0);
        lineHeight = 10.0f;
        break;
    default:
        if (entry->unknown11c == 1.0f) vm->flags2 &= ~4u; else vm->flags2 |= 4;
        advance = render->defaultAdvance * entry->unknown11c;
        lineHeight = 14.0f;
    }
    if (entry->unknown13c == 0)
    {
        const unsigned char *text = reinterpret_cast<const unsigned char *>(entry->text);
        switch (entry->flags)
        {
        case 2: case 3:
            for (; *text; ++text)
            {
                if (*text == '.')
                    vm->origin.x = static_cast<float>(vm->origin.x - entry->unknown11c * 4.0 * 0.5);
                else
                    vm->origin.x = static_cast<float>(vm->origin.x - advance * 0.5);
            }
            break;
        case 4: case 5:
            for (; *text; ++text)
            {
                if (*text == ',')
                    vm->origin.x = static_cast<float>(vm->origin.x - entry->unknown11c * 4.0 * 0.5);
                else
                    vm->origin.x = static_cast<float>(vm->origin.x - advance * 0.5);
            }
            break;
        case 6: case 7:
            for (; *text; ++text)
            {
                if (*text == '.')
                    vm->origin.x = static_cast<float>(vm->origin.x - entry->unknown11c * 4.0 * 0.5);
                else
                    vm->origin.x = static_cast<float>(vm->origin.x - advance * 0.5);
            }
            break;
        case 8: case 9:
            for (; *text; ++text)
            {
                if (*text == 'A' || *text == 'E')
                    vm->origin.x = static_cast<float>(vm->origin.x - entry->unknown11c * 6.0 * 0.5);
                else if (*text == ':' || *text == '/' || *text == '.')
                    vm->origin.x = static_cast<float>(vm->origin.x - entry->unknown11c * 3.0 * 0.5);
                else
                    vm->origin.x = static_cast<float>(vm->origin.x - advance * 0.5);
            }
            break;
        default:
            vm->origin.x = static_cast<float>(vm->origin.x - length * advance * 0.5);
        }
    }
    else if (entry->unknown13c == 2)
    {
        const unsigned char *text = reinterpret_cast<const unsigned char *>(entry->text);
        switch (entry->flags)
        {
        case 2: case 3:
            for (; *text; ++text)
            {
                if (*text == '.')
                    vm->origin.x = static_cast<float>(vm->origin.x - entry->unknown11c * 4.0);
                else
                    vm->origin.x = static_cast<float>(vm->origin.x - advance);
            }
            break;
        case 4: case 5:
            for (; *text; ++text)
            {
                if (*text == ',')
                    vm->origin.x = static_cast<float>(vm->origin.x - entry->unknown11c * 4.0);
                else
                    vm->origin.x = static_cast<float>(vm->origin.x - advance);
            }
            break;
        case 6: case 7:
            for (; *text; ++text)
            {
                if (*text == '.')
                    vm->origin.x = static_cast<float>(vm->origin.x - entry->unknown11c * 4.0);
                else
                    vm->origin.x = static_cast<float>(vm->origin.x - advance);
            }
            break;
        case 8: case 9:
            for (; *text; ++text)
            {
                if (*text == 'A' || *text == 'E')
                    vm->origin.x = static_cast<float>(vm->origin.x - entry->unknown11c * 6.0);
                else if (*text == ':' || *text == '/' || *text == '.')
                    vm->origin.x = static_cast<float>(vm->origin.x - entry->unknown11c * 3.0);
                else
                    vm->origin.x = static_cast<float>(vm->origin.x - advance);
            }
            break;
        default:
            vm->origin.x = static_cast<float>(vm->origin.x - length * advance);
        }
    }
    if (entry->unknown140 == 0)
        vm->origin.y = static_cast<float>(vm->origin.y - lineHeight * 0.5);
    else if (entry->unknown140 == 2)
        vm->origin.y -= lineHeight;

    for (const unsigned char *text = reinterpret_cast<const unsigned char *>(entry->text); *text; ++text)
    {
        unsigned char character = *text;
        if (character == '\n')
        {
            vm->origin.y = entry->unknown120 * lineHeight + vm->origin.y;
            vm->origin.x = entry->position.x;
            continue;
        }
        if (character == ' ')
        {
            vm->origin.x += advance;
            continue;
        }
        switch (entry->flags)
        {
        case 0: SetAnimationVmSprite(vm, &render->fontDocument->sprites[character - 32]); break;
        case 1: SetAnimationVmSprite(vm, &render->fontDocument->sprites[character + 66]); break;
        case 2: case 3:
            advance = static_cast<float>(7.0 * entry->unknown11c);
            if (character == '/') SetAnimationVmSprite(vm, &render->fontDocument->sprites[237]);
            else if (character == ':') SetAnimationVmSprite(vm, &render->fontDocument->sprites[238]);
            else if (character == '-') SetAnimationVmSprite(vm, &render->fontDocument->sprites[239]);
            else if (character == '*') SetAnimationVmSprite(vm, &render->fontDocument->sprites[240]);
            else if (character == '%') SetAnimationVmSprite(vm, &render->fontDocument->sprites[241]);
            else if (character == '$') SetAnimationVmSprite(vm, &render->fontDocument->sprites[295]);
            else if (character == '.')
            {
                SetAnimationVmSprite(vm, &render->fontDocument->sprites[242]);
                advance = static_cast<float>(entry->unknown11c * 4.0);
            }
            else SetAnimationVmSprite(vm, &render->fontDocument->sprites[character + 179]);
            break;
        case 4: case 5:
            advance = static_cast<float>(12.0 * entry->unknown11c);
            vm->origin.y = entry->position.y;
            if (character == '/') SetAnimationVmSprite(vm, &render->fontDocument->sprites[253]);
            else if (character == '.') SetAnimationVmSprite(vm, &render->fontDocument->sprites[254]);
            else if (character == 's') SetAnimationVmSprite(vm, &render->fontDocument->sprites[255]);
            else if (character == '*') SetAnimationVmSprite(vm, &render->fontDocument->sprites[256]);
            else if (character == ',')
            {
                SetAnimationVmSprite(vm, &render->fontDocument->sprites[257]);
                advance = static_cast<float>(entry->unknown11c * 4.0);
                vm->origin.y = static_cast<float>(entry->position.y + 3.0);
            }
            else SetAnimationVmSprite(vm, &render->fontDocument->sprites[character + 195]);
            break;
        case 6: case 7:
            advance = static_cast<float>(entry->unknown11c * 9.0);
            vm->origin.y = entry->position.y;
            if (character == '.')
            {
                SetAnimationVmSprite(vm, &render->fontDocument->sprites[268]);
                advance = static_cast<float>(entry->unknown11c * 4.0);
            }
            else if (character == '%') SetAnimationVmSprite(vm, &render->fontDocument->sprites[269]);
            else if (character == '*') SetAnimationVmSprite(vm, &render->fontDocument->sprites[270]);
            else if (character == '+') SetAnimationVmSprite(vm, &render->fontDocument->sprites[271]);
            else if (character == '/') SetAnimationVmSprite(vm, &render->fontDocument->sprites[272]);
            else if (character == '(') SetAnimationVmSprite(vm, &render->fontDocument->sprites[273]);
            else if (character == ')') SetAnimationVmSprite(vm, &render->fontDocument->sprites[274]);
            else SetAnimationVmSprite(vm, &render->fontDocument->sprites[character + 210]);
            break;
        case 8: case 9:
            advance = static_cast<float>(entry->unknown11c * 8.0);
            vm->origin.y = entry->position.y;
            if (character == 'E')
            {
                SetAnimationVmSprite(vm, &render->fontDocument->sprites[285]);
                advance = static_cast<float>(entry->unknown11c * 14.0);
            }
            else if (character == 'A')
            {
                SetAnimationVmSprite(vm, &render->fontDocument->sprites[286]);
                advance = static_cast<float>(entry->unknown11c * 14.0);
            }
            else if (character == '/')
            {
                SetAnimationVmSprite(vm, &render->fontDocument->sprites[287]);
                advance = static_cast<float>(entry->unknown11c * 6.0);
            }
            else if (character == '-') SetAnimationVmSprite(vm, &render->fontDocument->sprites[288]);
            else if (character == ':')
            {
                SetAnimationVmSprite(vm, &render->fontDocument->sprites[289]);
                advance = static_cast<float>(entry->unknown11c * 6.0);
            }
            else if (character == '.')
            {
                SetAnimationVmSprite(vm, &render->fontDocument->sprites[290]);
                advance = static_cast<float>(entry->unknown11c * 6.0);
            }
            else SetAnimationVmSprite(vm, &render->fontDocument->sprites[character + 227]);
        }
        float height = vm->sprite->height;
        float width = vm->sprite->width;
        vm->flags |= 8;
        DebugTextVmMetricsView *metrics = reinterpret_cast<DebugTextVmMetricsView *>(vm);
        metrics->width = width;
        metrics->height = height;
        if (entry->unknown130)
        {
            vm->default3c4 = static_cast<int>(entry->color & 0xff000000);
            unsigned int color = entry->color;
            vm->origin.x = static_cast<float>(vm->origin.x + 2.0);
            vm->origin.y = static_cast<float>(2.0 + vm->origin.y);
            reinterpret_cast<unsigned char *>(&vm->default3c4)[3] = static_cast<unsigned char>(color >> 25);
            DrawDebugGlyph(vm);
            vm->origin.x = static_cast<float>(vm->origin.x - 2.0);
            vm->origin.y = static_cast<float>(vm->origin.y - 2.0);
        }
        vm->default3c4 = static_cast<int>(entry->color);
        DrawDebugGlyph(vm);
        vm->origin.x = advance + vm->origin.x;
    }
}
