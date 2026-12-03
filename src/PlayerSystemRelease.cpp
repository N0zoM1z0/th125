#include "PlayerResources.hpp"

void DestroyPlayerSystem()
{
    PlayerSystemView *player = g_PlayerSystem;
    if (player)
    {
        player->~PlayerSystemView();
        operator delete(player);
    }
}
