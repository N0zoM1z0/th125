#include "BgmFade.hpp"

void __stdcall SetBgmFadeVolume(BgmFadePlayerView *player, int volume)
{
    BgmSoundBufferView **buffers = player->buffers;
    if (g_BgmVolumePercent)
    {
        float ratio = static_cast<float>(g_BgmVolumePercent / 100.0);
        float inverse = 1.0f - ratio;
        float square = inverse * inverse;
        float gain = 1.0f - square;
        int raisedVolume = static_cast<int>(static_cast<unsigned int>(volume) + 5000u);
        BgmSoundBufferView *buffer = *buffers;
        buffer->vtable->setVolume(buffer, static_cast<int>(gain * raisedVolume) - 5000);
    }
    else
    {
        BgmSoundBufferView *buffer = *buffers;
        buffer->vtable->setVolume(buffer, -10000);
    }
}
