// Match the loader's caller walking the retail voice and sample tables.
#include "SoundEffectLoad.hpp"
#include "BulletSoundQueue.hpp"

extern const char *g_SoundWaveFilenames[58];

extern "C" int SoundEffectLoadProbe()
{
    const BulletSoundMetadata *metadata = g_BulletSoundMetadata;
    BulletSoundVoiceView *voice = g_BulletSoundPlayer.voices;
    for (; metadata != g_BulletSoundMetadata + 69 && g_SoundEffectLoadState != 2;
        ++metadata, ++voice)
    {
        const DWORD sample = reinterpret_cast<const DWORD *>(metadata)[1];
        int result = LoadSoundEffectVoice(reinterpret_cast<SoundEffectPlaybackView *>(voice),
            g_SoundWaveFilenames[sample]);
        if (result) return result;
    }
    return 0;
}
