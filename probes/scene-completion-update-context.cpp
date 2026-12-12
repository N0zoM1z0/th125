#include "SceneCompletionUpdate.hpp"
#include "AnimationVmActions.hpp"

typedef int (__fastcall *SceneCompletionCallback)(void *);
SceneCompletionCallback volatile g_SceneCompletionTickSlot = SceneCompletionTickCallback;

extern "C" int __stdcall SceneCompletionUpdateProbe(SceneCompletionUpdateView *self,
    AnimationVmId id, short event)
{
    SetAnimationInterruptById(id, event);
    return g_SceneCompletionTickSlot(self);
}
