#include "PlayerCameraUpdate.hpp"

// One bounded entry per camera math helper, each forwarding its own inputs.
extern "C" float __stdcall PlayerCameraDistanceProbe(const CameraVector *position,
    const CameraVector *reference)
{
    return PlayerCameraDistance(position, reference);
}

extern "C" float __stdcall PlayerCameraAngleToPlayerProbe(const CameraVector *position)
{
    return PlayerCameraAngleToPlayer(position);
}

extern "C" float __stdcall PlayerCameraVectorAngleProbe(const CameraVector *vector)
{
    return PlayerCameraVectorAngle(vector);
}

extern "C" float __stdcall PlayerCameraAbsoluteProbe(float value)
{
    return PlayerCameraAbsolute(value);
}
