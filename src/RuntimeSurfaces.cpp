#include "RuntimeSurfaces.hpp"

namespace
{
struct RuntimeSurfaceCamera
{
    unsigned char storage[0x118];
};

struct RuntimeSurfaceOwnerView
{
    unsigned char unknown000[8];
    IDirect3DDevice9 *device;
    unsigned char unknown00c[0x1ac - 0xc];
    IDirect3DSurface9 *primarySurface, *secondarySurface, *backBuffer;
    unsigned int unknown1b8;
    CreatedAnimationVmView *primaryVm, *secondaryVm, *overlayVm;
    unsigned char unknown1c8[0x204 - 0x1c8];
    RuntimeSurfaceCamera cameras[3];
    unsigned char unknown54c[0x588 - 0x54c];
    AnimationDocumentView *animation;
};
// A document binds its script to the already allocated surface VM.
__forceinline void BindSurfaceAnimation(AnimationDocumentView *document, int script,
    CreatedAnimationVmView *vm)
{
    InitializeDocumentAnimation(vm, document, script);
}
typedef char SurfacePrimaryOffset[(offsetof(RuntimeSurfaceOwnerView, primarySurface) == 0x1ac) ? 1 : -1];
typedef char SurfaceVmOffset[(offsetof(RuntimeSurfaceOwnerView, primaryVm) == 0x1bc) ? 1 : -1];
typedef char SurfaceCameraOffset[(offsetof(RuntimeSurfaceOwnerView, cameras) == 0x204) ? 1 : -1];
typedef char SurfaceAnimationOffset[(offsetof(RuntimeSurfaceOwnerView, animation) == 0x588) ? 1 : -1];
}

void __stdcall EnsureRuntimeSurfaces(MainRuntimeView *self)
{
    RuntimeSurfaceOwnerView &runtime = *reinterpret_cast<RuntimeSurfaceOwnerView *>(self);
    if (runtime.primarySurface)
        return;
    const volatile RuntimeSurfaceOwnerView &published = runtime;
    runtime.animation->textures[2].texture->GetSurfaceLevel(0, &runtime.primarySurface);
    CreatedAnimationVmView *primaryVm = published.primaryVm;
    BindSurfaceAnimation(published.animation, 82, primaryVm);
    if (!runtime.primarySurface)
        runtime.cameras[2] = runtime.cameras[0];
    runtime.animation->textures[3].texture->GetSurfaceLevel(0, &runtime.secondarySurface);
    CreatedAnimationVmView *secondaryVm = published.secondaryVm;
    BindSurfaceAnimation(published.animation, 85, secondaryVm);
    CreatedAnimationVmView *overlayVm = published.overlayVm;
    BindSurfaceAnimation(published.animation, 82, overlayVm);
    runtime.device->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &runtime.backBuffer);
}

void ReleaseRuntimeSurfaces()
{
    RuntimeSurfaceOwnerView &runtime = *reinterpret_cast<RuntimeSurfaceOwnerView *>(&g_MainRuntime);
    if (runtime.primarySurface)
    {
        runtime.primarySurface->Release();
        runtime.primarySurface = 0;
    }
    if (runtime.secondarySurface)
    {
        runtime.secondarySurface->Release();
        runtime.secondarySurface = 0;
    }
    if (runtime.backBuffer)
    {
        runtime.backBuffer->Release();
        runtime.backBuffer = 0;
    }
    runtime.primarySurface = 0;
}
