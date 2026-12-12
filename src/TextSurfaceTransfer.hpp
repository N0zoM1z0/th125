#pragma once
#include <d3d9.h>
#include <stddef.h>

// Physical view used by the DIB/surface transfers. The nominal owner and
// relationship to the existing global text workspace remain unconfirmed.
struct TextSurfaceTransferView
{
    unsigned char noise[0x100];
    D3DFORMAT format;
    int width, height;
    unsigned int imageBytes;
    int pitch;
    HDC dc;
    HGDIOBJ previousBitmap;
    HBITMAP bitmap;
    unsigned char *pixels;

    bool ReadFromSurface(IDirect3DSurface9 *surface);
    bool WriteToSurface(IDirect3DSurface9 *surface);
    bool BlendToSurface(IDirect3DSurface9 *surface, int x, int y, int copyWidth, int copyHeight);
};
typedef char TransferBitmapOffset[(offsetof(TextSurfaceTransferView, bitmap) == 0x11c) ? 1 : -1];
typedef char TransferPixelsOffset[(offsetof(TextSurfaceTransferView, pixels) == 0x120) ? 1 : -1];
