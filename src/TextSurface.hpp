#pragma once
#include <d3d9.h>
#include <stddef.h>

// Partial physical GDI text workspace at TH125 0x4B3180.
struct TextSurfaceView
{
    unsigned char noise[0x100];
    D3DFORMAT format;
    int width, height;
    unsigned int imageBytes;
    int pitch;
    HDC dc;
    HGDIOBJ previousBitmap;
    HBITMAP bitmap;
    void *pixels;
};

extern TextSurfaceView g_TextSurface;
struct TextPixelFormat
{
    int format, bits;
    DWORD alphaMask, redMask, greenMask, blueMask;
};
struct TextRandomStateView
{
    unsigned short seed, unknown002;
    unsigned int calls;
};

extern const TextPixelFormat g_TextPixelFormats[];
extern TextRandomStateView g_TextRandomState;
extern const char g_TextFontFaceGothic[], g_TextFontFaceMincho[];
extern HFONT g_TextFont0, g_TextFont1, g_TextFont2, g_TextFontDefault;
bool __cdecl ReleaseTextSurface();
bool __stdcall CreateTextSurface(D3DFORMAT format);
void InitializeTextResources();
bool __stdcall InvertTextSurfaceAlpha(int rows);
bool __stdcall FillTextSurfaceTransparentColors(unsigned int rows);

typedef char TextSurfaceFormatOffset[(offsetof(TextSurfaceView, format) == 0x100) ? 1 : -1];
typedef char TextSurfaceWidthOffset[(offsetof(TextSurfaceView, width) == 0x104) ? 1 : -1];
typedef char TextSurfaceHeightOffset[(offsetof(TextSurfaceView, height) == 0x108) ? 1 : -1];
typedef char TextSurfaceBytesOffset[(offsetof(TextSurfaceView, imageBytes) == 0x10c) ? 1 : -1];
typedef char TextSurfacePitchOffset[(offsetof(TextSurfaceView, pitch) == 0x110) ? 1 : -1];
typedef char TextSurfaceDcOffset[(offsetof(TextSurfaceView, dc) == 0x114) ? 1 : -1];
typedef char TextSurfacePixelsOffset[(offsetof(TextSurfaceView, pixels) == 0x120) ? 1 : -1];
typedef char TextPixelFormatSize[(sizeof(TextPixelFormat) == 24) ? 1 : -1];
typedef char TextRandomStateSize[(sizeof(TextRandomStateView) == 8) ? 1 : -1];
