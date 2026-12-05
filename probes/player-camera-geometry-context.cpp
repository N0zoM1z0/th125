#include "PlayerCameraUpdate.hpp"

// The camera resizes its offset in place and rebuilds it from polar form.
extern "C" void __stdcall PlayerCameraGeometryProbe(CameraVector *offset, float angle, float radius)
{
    PlayerCameraVectorLength(offset, offset, radius);
    offset->SetPolar(angle, radius);
}
