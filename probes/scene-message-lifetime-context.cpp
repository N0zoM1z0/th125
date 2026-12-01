#include "SceneMessage.hpp"
#include "SceneMessageCallbacks.hpp"

extern "C" int __stdcall SceneMessageLifetimeProbe(SceneMessageView *message, int remove)
{
    if (remove) return RemoveSceneMessage(message);
    message->~SceneMessageView();
    return 0;
}
