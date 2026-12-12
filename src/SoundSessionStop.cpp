#include "BulletSoundQueue.hpp"
#include "SoundEffectPlayback.hpp"

// Retain the playback flag for the session resume pass. The native loop
// reloads the voice's buffer after querying its status.
void StopSessionSoundEffects()
{
    g_BulletSoundPlayer.sounds[0] = -1;
    SoundEffectPlaybackView *voices =
        reinterpret_cast<SoundEffectPlaybackView *>(g_BulletSoundPlayer.voices);
    DWORD status;
    for (int index = 0; index < 69; ++index)
    {
        SoundEffectPlaybackView *voice = voices + index;
        BgmSoundBufferView *buffer = voice->buffer;
        voice->wasPlaying = 0;
        if (buffer)
        {
            buffer->vtable->getStatus(buffer, &status);
            voice->wasPlaying = status & 1;
            buffer = voice->buffer;
            buffer->vtable->stop(buffer);
        }
    }
}
