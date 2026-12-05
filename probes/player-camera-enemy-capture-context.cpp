#include "PlayerCameraShotResult.hpp"

// The shot release captures enemies inside the frame.
extern "C" int __stdcall PlayerCameraEnemyCaptureProbe(const CameraVector *center,
    const CameraVector *extent, float angle, int *blocked)
{
    return CapturePlayerCameraEnemies(center, extent, angle, blocked);
}
