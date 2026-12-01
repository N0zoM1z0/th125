#include "GameState.hpp"
#include "StageTimerAdd.hpp"

extern "C" int __stdcall GameStateUpdateProbe(GameStateView *state,
    StageTimerView *timer, float frames)
{
    RefreshSceneState(state);
    return AddStageTimer(timer, frames);
}
