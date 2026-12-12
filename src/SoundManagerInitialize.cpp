#include "SoundManagerInitialize.hpp"
#include "SoundEffectPlayback.hpp"
#include <string.h>

namespace
{
struct SoundManagerInitializationView
{
    unsigned char unknown000[0x1988];
    SoundEffectPlaybackView voices[69];
    unsigned char unknown2000[0x539c - 0x2000];
};
typedef char SoundManagerInitializationLayout[
    (offsetof(SoundManagerInitializationView, voices) == 0x1988 &&
     sizeof(SoundManagerInitializationView) == 0x539c) ? 1 : -1];
}

BulletSoundPlayerView *InitializeSoundManagerQueue()
{
    SoundManagerInitializationView &manager =
        reinterpret_cast<SoundManagerInitializationView &>(g_BulletSoundPlayer);
    memset(&manager, 0, sizeof(manager));
    for (int index = 0; index < 69; ++index)
    {
        SoundEffectPlaybackView *voice = manager.voices + index;
        voice->priority = -1;
        const BulletSoundMetadata *metadata = g_BulletSoundMetadata;
        for (; metadata; ++metadata)
            if (*reinterpret_cast<const int *>(metadata) == index) break;
        voice->index = index;
        voice->metadata = reinterpret_cast<const SoundEffectPlaybackMetadata *>(metadata);
    }
    return &g_BulletSoundPlayer;
}
