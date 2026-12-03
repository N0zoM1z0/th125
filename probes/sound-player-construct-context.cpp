// Compile-only streaming construction with the audio dispatcher's refill and playback calls.
#include "SoundPlayerOwner.hpp"
#include "BgmPlayback.hpp"
#include <new>

extern "C" HRESULT __stdcall SoundPlayerConstructProbe(CStreamingSound **target,
    BgmSoundBufferView *buffer, DWORD bytes, BgmStreamView *stream, DWORD notifySize, int operation)
{
    // The queue's refill command passes a live player, buffer, and repeat flag.
    if (operation == 1)
        return g_BgmFadePlayer->RefillBuffer(buffer, stream->format->dataSize != 0);
    if (operation == 2)
        return PlayBgmLooped(reinterpret_cast<BgmFadePlayerView *>(*target));
    if (operation == 3)
    {
        AdvanceBgmFade();
        return S_OK;
    }
    CStreamingSound *owner = new CStreamingSound(buffer, bytes, stream, notifySize);
    *target = owner;
    return owner ? S_OK : E_OUTOFMEMORY;
}
