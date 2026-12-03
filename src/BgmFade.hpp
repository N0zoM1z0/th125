#pragma once
#include <Windows.h>
#include <stddef.h>

struct BgmSoundBufferView;
struct BgmSoundBufferVtable
{
    void *unknown000[15];
    HRESULT (__stdcall *setVolume)(BgmSoundBufferView *, LONG);
    void *setPan, *setFrequency;
    HRESULT (__stdcall *stop)(BgmSoundBufferView *);
};
struct BgmSoundBufferView
{
    const BgmSoundBufferVtable *vtable;
};

struct BgmFadePlayerView
{
    unsigned int unknown000;
    BgmSoundBufferView **buffers;
    unsigned char unknown008[0xc];
    int fadeRemaining, fadeLength, fadeMode;
};

extern BgmFadePlayerView *g_BgmFadePlayer;
extern int g_BgmVolumePercent;

void __stdcall SetBgmFadeVolume(BgmFadePlayerView *player, int volume);
void AdvanceBgmFade();

typedef char BgmBufferSetVolumeOffset[(offsetof(BgmSoundBufferVtable, setVolume) == 0x3c) ? 1 : -1];
typedef char BgmBufferStopOffset[(offsetof(BgmSoundBufferVtable, stop) == 0x48) ? 1 : -1];
typedef char BgmFadeRemainingOffset[(offsetof(BgmFadePlayerView, fadeRemaining) == 0x14) ? 1 : -1];
typedef char BgmFadeModeOffset[(offsetof(BgmFadePlayerView, fadeMode) == 0x1c) ? 1 : -1];
