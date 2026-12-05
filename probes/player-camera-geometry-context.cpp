#include "PlayerCameraUpdate.hpp"

// The camera resizes its offset in place and rebuilds it from polar form.
extern "C" void __stdcall PlayerCameraGeometryProbe(CameraVector *offset, float angle, float radius)
{
    PlayerCameraVectorLength(offset, offset, radius);
    offset->SetPolar(angle, radius);
}

// The camera polls its target-frame VMs, clearing ids that have expired.
extern "C" int __stdcall PlayerCameraAnimationProbe(PlayerCameraUpdateView *camera)
{
    return HasPlayerCameraAnimation(&camera->animationIds[9]) &&
        HasPlayerCameraAnimation(&camera->animationIds[10]);
}
