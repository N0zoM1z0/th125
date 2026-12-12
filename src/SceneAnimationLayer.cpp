#include "SceneAnimationLayer.hpp"
#include "MainRuntime.hpp"

namespace
{
struct AnimationLayerRegistry
{
    unsigned char unknown000[0x88d6d0];
    CreatedAnimationVmView layers[1];

    __forceinline CreatedAnimationVmView *Head(int layer)
    {
        // Each layer has an embedded VM-shaped sentinel; only its next
        // link is consumed here. The number of sentinels is not asserted.
        CreatedAnimationVmView *sentinel = reinterpret_cast<CreatedAnimationVmView *>(
            reinterpret_cast<unsigned char *>(this) + 0x88d6d0) + layer;
        return sentinel->renderNext;
    }
};
struct AnimationLayerCallbackView
{
    unsigned char unknown000[0x494];
    void (__thiscall *drawCallback)(CreatedAnimationVmView *);
};
}

int __stdcall DrawSceneAnimationLayer(AnimationManagerView *renderer, int layer)
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    for (CreatedAnimationVmView *vm = reinterpret_cast<AnimationLayerRegistry *>(renderer)->Head(layer);
        vm; vm = vm->renderNext)
    {
        if (!(vm->flags & 0x20000000))
        {
            void (__thiscall *callback)(CreatedAnimationVmView *) =
                reinterpret_cast<AnimationLayerCallbackView *>(vm)->drawCallback;
            if (callback) callback(vm);
            RenderAnimationVm(vm, renderer);
        }
    }
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    return 1;
}
