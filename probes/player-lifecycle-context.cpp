#include "PlayerResources.hpp"
#include <new>

extern "C" PlayerSystemView *__stdcall PlayerLifecycleProbe(
    PlayerSystemView *player, unsigned int operation)
{
    if (operation == 0) return new (player) PlayerSystemView;
    if (operation == 1) player->Initialize();
    if (operation == 2) player->~PlayerSystemView();
    if (operation == 3) return CreatePlayerSystem();
    if (operation == 4) LoadPlayerData(player);
    return player;
}
