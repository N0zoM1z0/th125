// Non-runnable compiler context for independent observations of the clock.
#include "SceneClock.hpp"

extern "C" double __stdcall SceneClockProbe()
{
    double first = ReadSceneClock();
    return first + ReadSceneClock();
}
