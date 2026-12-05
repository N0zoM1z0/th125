#include "PlayerCameraUpdate.hpp"

// One bounded entry per camera math helper, each forwarding its own inputs.
extern "C" float __stdcall PlayerCameraDistanceProbe(const CameraVector *position,
    const CameraVector *reference)
{
    return PlayerCameraDistance(position, reference);
}

// The camera aims at its locked boss target.
extern "C" float __stdcall PlayerCameraAngleToPlayerProbe()
{
    return PlayerCameraAngleToPlayer(&g_PlayerCameraEnemies->target->position);
}

extern "C" float __stdcall PlayerCameraVectorAngleProbe(const CameraVector *vector)
{
    return PlayerCameraVectorAngle(vector);
}

extern "C" float __stdcall PlayerCameraAbsoluteProbe(float value)
{
    return PlayerCameraAbsolute(value);
}

int __stdcall PlayerCameraFrameContainsCircle(float x, float y, float width, float height,
    float angle, float pointX, float pointY, float radius);

extern "C" int __stdcall PlayerCameraFrameProbe(float x, float y, float width, float height,
    float angle, float pointX, float pointY, float radius)
{
    return PlayerCameraFrameContainsCircle(x, y, width, height, angle, pointX, pointY, radius);
}

float __stdcall PlayerCameraShotAngleDifference(float angle, float reference);

extern "C" float __stdcall PlayerCameraShotAngleDifferenceProbe(float angle, float reference)
{
    return PlayerCameraShotAngleDifference(angle, reference);
}
