// Compile-only pan averaging corresponding to the audio dispatcher's voice path.
#include "SoundEffectPlayback.hpp"

extern "C" void __stdcall SoundEffectPlayProbe(SoundEffectPlaybackView *voice,
    const int *pans, int count)
{
    int pan = 0;
    if (count > 0)
    {
        for (int i = 0; i < count; ++i)
            pan += pans[i];
        pan /= count;
    }
    PlaySoundEffectVoice(voice, pan);
}
