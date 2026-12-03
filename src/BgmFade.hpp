#pragma once
#include <Windows.h>
#include <stddef.h>

struct BgmSoundBufferView;
struct BgmSoundBufferVtable
{
    void *unknown000[9];
    HRESULT (__stdcall *getStatus)(BgmSoundBufferView *, DWORD *);
    void *initialize, *lock;
    HRESULT (__stdcall *play)(BgmSoundBufferView *, DWORD, DWORD, DWORD);
    HRESULT (__stdcall *setCurrentPosition)(BgmSoundBufferView *, DWORD);
    void *setFormat;
    HRESULT (__stdcall *setVolume)(BgmSoundBufferView *, LONG);
    void *setPan, *setFrequency;
    HRESULT (__stdcall *stop)(BgmSoundBufferView *);
    void *unlock;
    HRESULT (__stdcall *restore)(BgmSoundBufferView *);
};
struct BgmSoundBufferView
{
    const BgmSoundBufferVtable *vtable;
};

struct BgmStreamView
{
    unsigned char unknown000[0x78];
    int storageMode;
    unsigned char unknown07c[0x10];
    HANDLE file;
};

struct BgmFadePlayerView;
struct BgmPlayerVtable
{
    void (__thiscall *release)(BgmFadePlayerView *, unsigned int);
};
struct BgmFadePlayerView
{
    const BgmPlayerVtable *vtable;
    BgmSoundBufferView **buffers;
    unsigned int unknown008;
    BgmStreamView *stream;
    unsigned int bufferCount;
    int fadeRemaining, fadeLength, fadeMode;
    int unknown020, loopPlayback, unknown028, unknown02c;
    int playing, unknown034;
};

extern BgmFadePlayerView *g_BgmFadePlayer;
extern int g_BgmVolumePercent;

void __stdcall SetBgmFadeVolume(BgmFadePlayerView *player, int volume);
void AdvanceBgmFade();

typedef char BgmBufferStatusOffset[(offsetof(BgmSoundBufferVtable, getStatus) == 0x24) ? 1 : -1];
typedef char BgmBufferRestoreOffset[(offsetof(BgmSoundBufferVtable, restore) == 0x50) ? 1 : -1];
typedef char BgmBufferPositionOffset[(offsetof(BgmSoundBufferVtable, setCurrentPosition) == 0x34) ? 1 : -1];

typedef char BgmBufferSetVolumeOffset[(offsetof(BgmSoundBufferVtable, setVolume) == 0x3c) ? 1 : -1];
typedef char BgmBufferStopOffset[(offsetof(BgmSoundBufferVtable, stop) == 0x48) ? 1 : -1];
typedef char BgmFadeRemainingOffset[(offsetof(BgmFadePlayerView, fadeRemaining) == 0x14) ? 1 : -1];
typedef char BgmFadeModeOffset[(offsetof(BgmFadePlayerView, fadeMode) == 0x1c) ? 1 : -1];
