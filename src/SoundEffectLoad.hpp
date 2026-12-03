#pragma once
#include "SoundEffectPlayback.hpp"

extern int g_SoundEffectLoadState;

const unsigned char *__stdcall FindSoundWaveChunk(const unsigned char *chunk, DWORD *size,
    DWORD remaining, const char *name);
int __stdcall LoadSoundEffectVoice(SoundEffectPlaybackView *voice, const char *filename);
