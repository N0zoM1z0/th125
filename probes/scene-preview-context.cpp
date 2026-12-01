#include "ScenePreview.hpp"

extern "C" int __stdcall ScenePreviewProbe(SceneAssetsView *view)
{
    return ConsumeSceneAssets(view);
}

// Both interrupt operations have other native callers with varying codes.
extern "C" void __stdcall AnimationInterruptProbe(int id, short code, int immediate)
{
    if (immediate) RunAnimationInterrupt(id, code);
    else SetAnimationInterrupt(id, code);
}

extern "C" AnimationVmView *__stdcall AnimationLookupProbe(
    AnimationManagerView *manager, int id)
{
    return manager->FindVm(id);
}

extern "C" void __stdcall SceneAnimationProbe(SceneAssetsView *view, int script)
{
    CreateSceneAnimation(view, script);
}
