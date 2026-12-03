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

// Shared refill tail of the command-2 arms at 0x452E7B and 0x452E96.
extern "C" void __stdcall BgmPreparePlaybackProbe(BgmSoundBufferView *buffer, int &repeat, unsigned int &stage)
{
    repeat = g_BgmFadePlayer->stream->format->dataSize != 0;
    if (SUCCEEDED(g_BgmFadePlayer->RefillBuffer(buffer, repeat)))
        ++stage;
}
