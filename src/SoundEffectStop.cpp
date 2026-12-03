#include "PlayerCameraUpdate.hpp"
#include "BulletSoundQueue.hpp"
#include "BgmFade.hpp"

namespace
{
struct SoundEffectStopVoice
{
    BgmSoundBufferView *buffer;
    unsigned char unknown004[0x14 - 4];
    unsigned int wasPlaying;
};

typedef char SoundEffectStopVoiceSize[(sizeof(SoundEffectStopVoice) == sizeof(BulletSoundVoiceView)) ? 1 : -1];
}

void __stdcall StopPlayerCameraSound(int index)
{
    if (index < 0)
    {
        SoundEffectStopVoice *voices =
            reinterpret_cast<SoundEffectStopVoice *>(g_BulletSoundPlayer.voices);
        for (int i = 0; i < 69; ++i)
        {
            SoundEffectStopVoice &voice = voices[i];
            voice.wasPlaying = 0;
            if (voice.buffer)
            {
                DWORD status;
                voice.buffer->vtable->getStatus(voice.buffer, &status);
                voice.wasPlaying = status & 1;
                voice.buffer->vtable->stop(voice.buffer);
            }
        }
        return;
    }

    // The original x86 scan uses a signed address comparison for this static table.
    int channel = 0;
    for (const int *sound = g_BulletSoundPlayer.sounds;
         reinterpret_cast<INT_PTR>(sound) < reinterpret_cast<INT_PTR>(g_BulletSoundPlayer.sounds + 12); ++sound, ++channel)
    {
        if (*sound < 0)
        {
            if (channel < 12)
            {
                g_BulletSoundPlayer.sounds[channel] = index;
                g_BulletSoundPlayer.counts[channel] = -1;
            }
            return;
        }
        if (*sound == index)
        {
            g_BulletSoundPlayer.counts[channel] = -1;
            return;
        }
    }
}
