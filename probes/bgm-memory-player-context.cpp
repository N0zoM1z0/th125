// Expose the incoming factory arguments while retaining the refill/playback context.
#include "BgmMemoryPlayer.hpp"
#include "BgmPlayback.hpp"

extern "C" HRESULT __stdcall BgmMemoryFactoryProbe(CStreamingSound **out, const unsigned char *pcm,
    BgmSoundDevice *device, DWORD pcmBytes, const BgmStreamFormatView *format,
    GUID algorithm, DWORD segmentSize, HANDLE event, int mode)
{
    if (mode == 1)
        return (*reinterpret_cast<BgmFadePlayerView **>(out))->RefillBuffer(0, format->dataSize != 0);
    if (mode == 2)
        return PlayBgmLooped(*reinterpret_cast<BgmFadePlayerView **>(out));
    if (mode == 3)
    {
        AdvanceBgmFade();
        return S_OK;
    }
    return device->CreateMemoryBgmPlayer(
        out, pcm, pcmBytes, format, algorithm, 16, segmentSize, event);
}
