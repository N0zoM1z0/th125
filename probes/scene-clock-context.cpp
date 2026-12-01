#include "SceneClock.hpp"

extern "C" double SceneClockProbe()
{
    return ReadSceneClock();
}
