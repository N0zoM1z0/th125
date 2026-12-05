#include "AnimationRenderTargets.hpp"
#include "AnimationDocument.hpp"
#include "MainRuntime.hpp"
#include "AnimationRuntime.hpp"

namespace
{
// Loaded-document slots of the animation manager rooted at g_AnimationManager.
struct AnimationDocumentSlotsView
{
    unsigned char unknown000[0x4bd0c0];
    AnimationDocumentView *files[32];
};
}

void __cdecl ReleaseAnimationRenderTargets()
{
    AnimationDocumentView **slot=reinterpret_cast<AnimationDocumentSlotsView *>(g_AnimationManager)->files;
    for(int remaining=32;remaining;++slot,--remaining)
    {
        if(*slot)
        {
            for(int index=0;index<(*slot)->textureCount;++index)
            {
                if(((*slot)->textures[index].flags&1) && (*slot)->textures[index].texture)
                {
                    (*slot)->textures[index].texture->Release();
                    (*slot)->textures[index].texture=0;
                }
            }
        }
    }
}

void __cdecl RecreateAnimationRenderTargets()
{
    AnimationDocumentView **slot=reinterpret_cast<AnimationDocumentSlotsView *>(g_AnimationManager)->files;
    D3DPRESENT_PARAMETERS &presentation=
        *reinterpret_cast<D3DPRESENT_PARAMETERS *>(g_MainRuntime.unknown00c+0xe8);
    for(int remaining=32;remaining;++slot,--remaining)
    {
        if(*slot)
        {
            for(int index=0;index<(*slot)->textureCount;++index)
            {
                if((*slot)->textures[index].flags&1)
                {
                    AnimationDocumentTextureView *texture=&(*slot)->textures[index];
                    texture->flags|=1;
                    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->CreateTexture(
                        presentation.BackBufferWidth,presentation.BackBufferHeight,1,
                        D3DUSAGE_RENDERTARGET,presentation.BackBufferFormat,D3DPOOL_DEFAULT,
                        &texture->texture,0);
                    texture->bytesPerPixel=presentation.BackBufferFormat==D3DFMT_X8R8G8B8?4:2;
                }
            }
        }
    }
}
