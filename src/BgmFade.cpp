#include "BgmFade.hpp"

static __forceinline int NextFadeFrame(BgmFadePlayerView *player)
{
    return player->fadeRemaining =
        static_cast<int>(static_cast<unsigned int>(player->fadeRemaining) - 1);
}

void AdvanceBgmFade()
{
    BgmFadePlayerView *player = g_BgmFadePlayer;
    if (!player) return;
    int *mode = &player->fadeMode;
    if (*mode == 1)
    {
        int frame = NextFadeFrame(player);
        if (frame <= 0)
        {
            BgmSoundBufferView **buffers = player->buffers;
            *mode = 0;
            BgmSoundBufferView *buffer = *buffers;
            buffer->vtable->stop(buffer);
        }
        else
            SetBgmFadeVolume(player, static_cast<int>(frame * 5000u) / player->fadeLength - 5000);
        player = g_BgmFadePlayer;
        mode = &player->fadeMode;
    }
    if (*mode == 2)
    {
        int frame = NextFadeFrame(player);
        if (frame <= 0)
            *mode = 0;
        else
            SetBgmFadeVolume(player, static_cast<int>(frame * (0u - 5000u)) / player->fadeLength);
        player = g_BgmFadePlayer;
        mode = &player->fadeMode;
    }
    if (*mode == 4)
    {
        int frame = NextFadeFrame(player);
        if (frame <= 0)
            *mode = 0;
        else
            SetBgmFadeVolume(player, static_cast<int>(frame * 1000u) / player->fadeLength - 1000);
        player = g_BgmFadePlayer;
        mode = &player->fadeMode;
    }
    if (*mode == 3)
    {
        int frame = NextFadeFrame(player);
        if (frame <= 0)
            *mode = 0;
        else
            return SetBgmFadeVolume(player, static_cast<int>(frame * (0u - 1000u)) / player->fadeLength);
    }
}
