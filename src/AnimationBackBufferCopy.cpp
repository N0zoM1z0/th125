#include "AnimationBackBufferCopy.hpp"
#include "AnimationDocument.hpp"
#include "MainRuntime.hpp"

extern "C" HRESULT WINAPI D3DXLoadSurfaceFromSurface(IDirect3DSurface9 *destination,
    const PALETTEENTRY *destinationPalette, const RECT *destinationRect,
    IDirect3DSurface9 *source, const PALETTEENTRY *sourcePalette,
    const RECT *sourceRect, DWORD filter, D3DCOLOR colorKey);

namespace
{
struct BackBufferDocumentSlots
{
    unsigned char unknown000[0x4bd0c0];
    AnimationDocumentView *files[32];
};
}

// Copy a queued backbuffer rectangle to the animation texture's level zero.
void __stdcall CopyBackBufferToAnimationTexture(AnimationDrawBatchView *renderer,
    const AnimationBackBufferCopyRequest *command)
{
    BackBufferDocumentSlots *slots =
        reinterpret_cast<BackBufferDocumentSlots *>(renderer);
    AnimationDocumentView *file = slots->files[command->documentIndex];
    if (!file->textures[command->textureIndex].texture)
        return;

    renderer->Flush();
    IDirect3DSurface9 *backBuffer;
    if (static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->GetBackBuffer(
        0, 0, D3DBACKBUFFER_TYPE_MONO, &backBuffer) != D3D_OK)
        return;

    IDirect3DSurface9 *textureSurface;
    if (slots->files[command->documentIndex]->textures[command->textureIndex].texture->GetSurfaceLevel(0, &textureSurface) != D3D_OK)
    {
        backBuffer->Release();
        return;
    }

    RECT sourceRect, destination;
    sourceRect.left = command->sourceX;
    sourceRect.top = command->sourceY;
    sourceRect.right = command->sourceX + command->sourceWidth;
    sourceRect.bottom = command->sourceY + command->sourceHeight;
    destination.left = command->destinationX;
    destination.top = command->destinationY;
    destination.right = command->destinationX + command->destinationWidth;
    destination.bottom = command->destinationY + command->destinationHeight;
    if (D3DXLoadSurfaceFromSurface(textureSurface, 0, &destination,
        backBuffer, 0, &sourceRect, 2, 0) == D3D_OK)
    {
        // The native owner re-reads the current file and its texture table
        // after the opaque D3DX transfer; the table is a short-lived local.
        AnimationDocumentTextureView *textures =
            slots->files[command->documentIndex]->textures;
        textures[command->textureIndex].texture->AddDirtyRect(0);
    }
    textureSurface->Release();
    backBuffer->Release();
}

void FlushAnimationBackBufferCopies()
{
    AnimationDrawBatchView *renderer = reinterpret_cast<AnimationDrawBatchView *>(g_AnimationManager);
    AnimationBackBufferCopyRequest *request = reinterpret_cast<AnimationBackBufferCopyRequest *>(renderer);
    int remaining = 4;
    do
    {
        if (request->documentIndex >= 0)
        {
            CopyBackBufferToAnimationTexture(renderer, request);
            request->documentIndex = -1;
        }
        ++request;
    } while (--remaining);
}
