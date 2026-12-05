#include "PlayerCameraUpdate.hpp"


// UpdatePlayerCamera moves the frame while a shot is being aimed.
extern "C" void __stdcall PlayerCameraMoveProbe(PlayerCameraUpdateView *camera)
{
    MovePlayerCamera(camera);
}
