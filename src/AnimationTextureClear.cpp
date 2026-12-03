#include "AnimationTextureClear.hpp"
#include <string.h>

void __stdcall ClearAnimationTexture(AnimationDocumentTextureView *texture)
{
    IDirect3DSurface9 *surface;
    texture->texture->GetSurfaceLevel(0, &surface);
    D3DLOCKED_RECT lock;
    D3DSURFACE_DESC description;
    surface->GetDesc(&description);
    surface->LockRect(&lock, 0, 0);
    memset(lock.pBits, 0, lock.Pitch * description.Height);
    surface->UnlockRect();
    if (surface)
        surface->Release();
}
