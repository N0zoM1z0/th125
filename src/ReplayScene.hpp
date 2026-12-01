#pragma once
#include "StageTimer.hpp"
#include <stddef.h>

struct SceneReplayView
{
    unsigned char unknown000[0x3614];
    unsigned int flags;
    StageTimerView delay;
};

extern SceneReplayView *g_SceneReplay;
void BeginReplayScene();
typedef char ReplayDelayOffset[(offsetof(SceneReplayView, delay) == 0x3618) ? 1 : -1];
