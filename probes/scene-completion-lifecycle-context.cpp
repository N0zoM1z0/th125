#include "SceneCompletionLifecycle.hpp"
#include "AnimationVmActions.hpp"

extern "C" SceneCompletionOwner *__stdcall SceneCompletionLifecycleProbe(int operation, AnimationVmId id, short interrupt)
{
    switch (operation)
    {
    case 0:
        ReleaseSceneCompletion();
        return CreateSceneCompletion();
    case 1:
        EnableSceneCompletionTasks();
        break;
    case 2:
        FinishSceneCompletion();
        break;
    default:
        SetAnimationInterruptById(id, interrupt);
        break;
    }
    return reinterpret_cast<SceneCompletionOwner *>(g_SceneCompletionTiming);
}
