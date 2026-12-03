#include "BgmPlayback.hpp"

// The two looped-start arms of command 2 in the native audio dispatcher.
extern "C" void __stdcall BgmPlayCommandProbe(int index, unsigned int &stage, unsigned int flags)
{
    BgmFadePlayerView *player = g_BgmFadePlayer;
    if (!(flags & 0x10) || index < 0)
    {
        if (!player || stage != 4) return;
        PlayBgmLooped(player);
    }
    else
    {
        if (stage != 7) return;
        PlayBgmLooped(player);
    }
    ++stage;
}

// Prime and refill arms of the native command-2 dispatcher. The buffer
// selection in stage 3 precedes Prime, which can replace the player.
extern "C" void __stdcall BgmPreparePlaybackProbe(int &index, unsigned int &stage, unsigned int flags)
{
    BgmFadePlayerView *player = g_BgmFadePlayer;
    if ((flags & 0x10) && index >= 0)
    {
        if (stage == 2)
        {
            if (!player || SUCCEEDED(PrimeBgmStream(player)))
                ++stage;
            return;
        }
        if (stage != 5) return;
    }
    else if (!player || stage != 3)
        return;

    BgmSoundBufferView *buffer = player->FirstBuffer();
    if (stage == 3)
        PrimeBgmStream(player);
    index = g_BgmFadePlayer->stream->format->dataSize != 0;
    if (SUCCEEDED(g_BgmFadePlayer->RefillBuffer(buffer, index)))
        ++stage;
}
