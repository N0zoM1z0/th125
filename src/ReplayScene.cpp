#include "ReplayScene.hpp"
#include "SceneMessage.hpp"

void BeginReplayScene()
{
    SceneReplayView *replay = g_SceneReplay;
    StartSceneMessage(2, 30, 0, 0, 11);
    if (!(replay->delay.flags & 1))
    {
        replay->delay.fraction = 0.0f;
        replay->delay.current = 0;
        replay->delay.previous = -999999;
        replay->delay.scale = &g_AnimationTimeScale;
        replay->delay.flags |= 1;
    }
    replay->delay.current = 30;
    replay->delay.fraction = 30.0f;
    replay->delay.previous = 29;
    replay->flags |= 2;
}
