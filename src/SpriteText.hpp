#pragma once
#include "AnimationDocument.hpp"

void __stdcall RenderSpriteText(int height, const char *text, int font,
    IDirect3DTexture9 *texture, const AnimationSpriteView *sprite, int x,
    COLORREF foreground, COLORREF shadow, int solid, unsigned int spacing);

// Ordinary declarations for the two GDI text rasterizers.
void __stdcall RenderOutlinedTextSurface(int font, const char *text, int x,
    const RECT *destination, int height, COLORREF foreground, COLORREF shadow,
    IDirect3DTexture9 *texture, unsigned int spacing);
void __stdcall RenderSolidTextSurface(int font, const RECT *destination,
    int x, int height, COLORREF color, const char *text, IDirect3DTexture9 *texture,
    unsigned int spacing);
