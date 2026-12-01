#pragma once
#include "MainRuntime.hpp"

// Additional observed fields beyond the existing runtime prefix.
struct SceneClockRuntimeView
{
    unsigned char unknown000[0xb20];
    LARGE_INTEGER frequency, origin;
};

extern double g_SceneClockMinimum;
double ReadSceneClock();
typedef char SceneClockFrequencyOffset[(offsetof(SceneClockRuntimeView, frequency) == 0xb20) ? 1 : -1];
typedef char SceneClockOriginOffset[(offsetof(SceneClockRuntimeView, origin) == 0xb28) ? 1 : -1];
