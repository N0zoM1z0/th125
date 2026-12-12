#include "SceneCompletionTiming.hpp"
#include "SceneClock.hpp"

extern "C" int __stdcall SceneCompletionTimingProbe(SceneCompletionTimingView *stage,
    int seconds, int hundredths, int operation)
{
    if (operation == 0)
    {
        SettleSceneCompletionTiming();
        return static_cast<int>(ReadSceneClock());
    }
    if (operation == 1) SetSceneCompletionCode(stage, seconds, hundredths);
    return CheckSceneCompletionCode(stage);
}
