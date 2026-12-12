#include "SceneCompletionUpdate.hpp"
#include "AnimationVmActions.hpp"

void FinishSceneCompletion();

extern "C" int __stdcall SceneCompletionFinishProbe(SceneCompletionUpdateView *stage,
    AnimationVmId id, short event, bool finish)
{
    if (finish)
        FinishSceneCompletion();
    else
        SetAnimationInterruptById(id, event);
    return UpdateSceneCompletionState(stage);
}
