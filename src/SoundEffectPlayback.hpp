#pragma once
#include "BgmFade.hpp"

struct SoundEffectPlaybackMetadata
{
    unsigned char prefix[8];
    short volume, priority;
    DWORD playFlags;
};

struct SoundEffectPlaybackView
{
    BgmSoundBufferView *buffer;
    int priority;
    const SoundEffectPlaybackMetadata *metadata;
    unsigned int index;
    LONG pan;
    unsigned int wasPlaying;
};

typedef char SoundEffectPlaybackSize[(sizeof(SoundEffectPlaybackView) == 0x18) ? 1 : -1];
typedef char SoundEffectPlayFlagsOffset[(offsetof(SoundEffectPlaybackMetadata, playFlags) == 0xc) ? 1 : -1];

extern int g_SoundEffectVolumePercent;
void __stdcall PlaySoundEffectVoice(SoundEffectPlaybackView *voice, LONG pan);
