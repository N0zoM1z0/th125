#include "SceneMessage.hpp"
#include "ReplayScene.hpp"

extern "C" SceneMessageView *__stdcall SceneMessageProbe(SceneMessageView *message,
    int kind, int duration, int value0, int value1, int drawPriority)
{
    InitializeSceneMessage(message, kind, duration, value0, value1, drawPriority);
    BeginReplayScene();
    return StartSceneMessage(kind, duration, value0, value1, drawPriority);
}
