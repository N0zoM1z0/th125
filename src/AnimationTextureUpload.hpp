#pragma once
#include "AnimationTexture.hpp"

int __stdcall UploadAnimationTextureImage(AnimationDocumentTextureView *texture,
    const unsigned char *data, unsigned int size, unsigned int format);
// TH125's region upload starts at row 32 and publishes a two-byte pixel format.
int __stdcall UploadAnimationTextureImageRegion(AnimationDocumentTextureView *texture,
    const unsigned char *data, unsigned int size);

extern "C" HRESULT WINAPI D3DXLoadSurfaceFromFileInMemory(IDirect3DSurface9 *destination,
    const PALETTEENTRY *destinationPalette, const RECT *destinationRect,
    const void *data, UINT size, const RECT *sourceRect, DWORD filter,
    D3DCOLOR colorKey, D3DXIMAGE_INFO *info);
