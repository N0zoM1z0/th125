#include "PlayerLifecycle.hpp"

PlayerSystemView *CreatePlayerSystem()
{
    PlayerSystemView *player = new PlayerSystemView;
    if (player->Initialize())
    {
        delete player;
        return 0;
    }
    return player;
}
