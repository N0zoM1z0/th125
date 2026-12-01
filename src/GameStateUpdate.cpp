#include "GameState.hpp"
#include "StageTimerAdd.hpp"

void __stdcall RefreshSceneState(GameStateView *state)
{
    ++state->sceneFrames;
    ++state->totalFrames;
    StageTimerView *timer = &state->time;
    AddStageTimer(timer, -1.0f);
    if (state->time.current < 0)
    {
        if (!(timer->flags & 1))
        {
            timer->fraction = 0.0f;
            timer->current = 0;
            timer->previous = -999999;
            timer->scale = &g_AnimationTimeScale;
            timer->flags |= 1;
        }
        timer->fraction = 0.0f;
        timer->current = 0;
        timer->previous = -1;
    }
}
