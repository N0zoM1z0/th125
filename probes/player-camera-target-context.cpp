#include "PlayerCameraUpdate.hpp"

// Enemy code and the shot summary ask for targets through a plain forward.
extern "C" int __stdcall PlayerCameraTargetProbe(PlayerCameraUpdateView *camera, float *distance,
    float *health, CameraVector *position, CameraVector *size)
{
    return PlayerCameraHasTarget(camera, distance, health, position, size);
}
