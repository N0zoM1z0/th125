#pragma once
#include "StageTimer.hpp"
#include <stddef.h>

struct CurvedLaserWaitView
{
    unsigned char unknown000[0x2f4];
    StageTimerView time;
    unsigned char unknown308[0x430 - 0x308];
    unsigned int activeActions;

    int Wait();
};
typedef char CurvedWaitTimeOffset[(offsetof(CurvedLaserWaitView, time) == 0x2f4) ? 1 : -1];
typedef char CurvedWaitActionsOffset[(offsetof(CurvedLaserWaitView, activeActions) == 0x430) ? 1 : -1];
