#include "PlayerResources.hpp"
#include "AnimationVmRetire.hpp"

extern "C" void __stdcall PlayerResetProbe(PlayerSystemView *player)
{
    ResetPlayerState(player);
}

extern "C" void __stdcall RetireAnimationVmProbe(int id)
{
    RetireAnimationVm(id);
}

extern "C" AnimationVmView *__stdcall PlayerFindVmProbe(
    AnimationManagerView *manager, int id)
{
    return manager->FindVm(id);
}
