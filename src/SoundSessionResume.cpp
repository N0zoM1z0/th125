#include "SoundSessionResume.hpp"
#include "BulletSoundQueue.hpp"
#include "SoundEffectPlayback.hpp"

// Resume only the voices which were playing when the session stopped.
void ResumeSessionSoundEffects()
{
    SoundEffectPlaybackView *voices =
        reinterpret_cast<SoundEffectPlaybackView *>(g_BulletSoundPlayer.voices);
    for (int i = 0; i < 69; ++i)
    {
        SoundEffectPlaybackView *voice = voices + i;
        if (voice->buffer && voice->wasPlaying)
            voice->buffer->vtable->play(voice->buffer, 0, 0, voice->metadata->playFlags);
    }
}
