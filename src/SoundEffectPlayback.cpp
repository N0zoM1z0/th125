#include "SoundEffectPlayback.hpp"
#include <intrin.h>

#pragma intrinsic(_ReadWriteBarrier)

typedef HRESULT (__stdcall *SetVoicePan)(BgmSoundBufferView *, LONG);

void __stdcall PlaySoundEffectVoice(SoundEffectPlaybackView *voice, LONG pan)
{
    if (!voice->buffer)
        return;

    voice->buffer->vtable->stop(voice->buffer);
    voice->buffer->vtable->setCurrentPosition(voice->buffer, 0);
    reinterpret_cast<SetVoicePan>(voice->buffer->vtable->setPan)(voice->buffer, pan);
    voice->pan = pan;

    // Publish the applied pan before sampling the live master volume.
    _ReadWriteBarrier();
    if (g_SoundEffectVolumePercent)
    {
        float volume = static_cast<float>(g_SoundEffectVolumePercent / 100.0);
        float attenuation = 1.0f - volume;
        float attenuationCubed = attenuation * attenuation * attenuation;
        float gain = 1.0f - attenuationCubed;
        voice->buffer->vtable->setVolume(voice->buffer,
            static_cast<LONG>(gain * (voice->metadata->volume + 5000)) - 5000);
    }
    else
        voice->buffer->vtable->setVolume(voice->buffer, -10000);

    voice->buffer->vtable->play(voice->buffer, 0, 0, voice->metadata->playFlags);
}
