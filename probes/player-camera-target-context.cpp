#include "PlayerCameraUpdate.hpp"

// The camera, the shot summary and the enemy code all ask for targets.
extern "C" int __stdcall PlayerCameraTargetProbe(PlayerCameraUpdateView *camera, float *distance,
    float *health, CameraVector *position, CameraVector *size)
{
    return PlayerCameraHasTarget(camera, distance, health, position, size) +
        PlayerCameraHasTarget(camera, 0, 0, 0, 0);
}
