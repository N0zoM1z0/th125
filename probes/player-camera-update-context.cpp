#include "PlayerCameraUpdate.hpp"
extern "C" void (__stdcall *g_PlayerCameraUpdateEntry)(PlayerCameraUpdateView *) = UpdatePlayerCamera;
extern "C" void __stdcall PlayerCameraUpdateProbe(PlayerCameraUpdateView *camera)
{
    UpdatePlayerCamera(camera);
}
