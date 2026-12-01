#include "SceneLifecycle.hpp"

extern "C" int __stdcall SceneLifecycleProbe(SceneLifecycleView *scene)
{
    return TickSceneLifecycle(scene);
}
