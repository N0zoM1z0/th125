#pragma once
#include "StageTimer.hpp"
#include "CameraVector.hpp"
#include <stddef.h>

// The acceleration control occupies an identical region of both laser types.
struct LaserAccelerationState
{
    unsigned char unknown000[0x5c];
    CameraVector velocity;
    float heading;
    unsigned char unknown06c[8];
    float speed;
    unsigned char unknown078[0xb8 - 0x78];
    StageTimerView accelerationTime;
    float speedDelta;
    unsigned char unknown0d0[4];
    CameraVector acceleration;
    int duration;
    unsigned char unknown0e4[0x430 - 0xe4];
    unsigned int activeActions;
};

struct LineLaserAccelerationView : LaserAccelerationState
{
    int Accelerate();
};
struct CurvedLaserAccelerationView : LaserAccelerationState
{
    int Accelerate();
};

typedef char LaserAccelerationTimeOffset[(offsetof(LaserAccelerationState, accelerationTime) == 0xb8) ? 1 : -1];
typedef char LaserAccelerationDeltaOffset[(offsetof(LaserAccelerationState, acceleration) == 0xd4) ? 1 : -1];
typedef char LaserAccelerationDurationOffset[(offsetof(LaserAccelerationState, duration) == 0xe0) ? 1 : -1];
typedef char LaserAccelerationActionsOffset[(offsetof(LaserAccelerationState, activeActions) == 0x430) ? 1 : -1];
