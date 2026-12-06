#include "PlayerCameraShotResult.hpp"
void __stdcall DisplayPlayerCameraPhotoBonuses(const CameraVector *position,
    const PlayerCameraShotSummary *summary, int animated);
// The photo HUD lists the shot bonuses, animated or as free-standing VMs.
extern "C" void __stdcall PlayerCameraBonusProbe(const CameraVector *position,
    const PlayerCameraShotSummary *summary, int animated)
{
    DisplayPlayerCameraPhotoBonuses(position, summary, animated);
}
