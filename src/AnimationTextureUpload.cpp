#include "AnimationTextureUpload.hpp"
#include "MainRuntime.hpp"

static __forceinline unsigned int SelectUploadTextureFormat(unsigned int format)
{
    if (*reinterpret_cast<const unsigned int *>(g_MainRuntime.unknown00c + 0x1f4) & 1)
    {
        D3DFORMAT mapped = g_AnimationTextureFormats[format];
        if (mapped == D3DFMT_A8R8G8B8 || mapped == D3DFMT_UNKNOWN)
            format = 5;
        else if (mapped == D3DFMT_R8G8B8)
            format = 3;
    }
    return format;
}

// TH125 0x0045E890..0x0045E922.
int __stdcall UploadAnimationTextureImage(AnimationDocumentTextureView *texture,
    const unsigned char *data, unsigned int size, unsigned int format)
{
    format = SelectUploadTextureFormat(format);
    texture->flags &= ~1u;
    texture->sourceSize = size;
    IDirect3DSurface9 *surface = 0;
    texture->texture->GetSurfaceLevel(0, &surface);
    D3DXLoadSurfaceFromFileInMemory(surface, 0, 0, data, size, 0, 1, 0, 0);
    surface->Release();
    FixAnimationTextureTransparentPixels(texture);
    texture->bytesPerPixel = g_AnimationTextureBytesPerPixel[format];
    return 0;
}

// TH125 0x0045E930..0x0045E9C4.
int __stdcall UploadAnimationTextureImageRegion(AnimationDocumentTextureView *texture,
    const unsigned char *data, unsigned int size)
{
    texture->flags &= ~1u;
    texture->sourceSize = size;
    IDirect3DSurface9 *surface = 0;
    texture->texture->GetSurfaceLevel(0, &surface);
    D3DSURFACE_DESC description;
    surface->GetDesc(&description);
    RECT destination = {0, 32, description.Width, description.Height};
    D3DXLoadSurfaceFromFileInMemory(surface, 0, &destination, data, size, 0, 1, 0, 0);
    surface->Release();
    FixAnimationTextureTransparentPixels(texture);
    texture->bytesPerPixel = 2;
    return 0;
}
