#pragma once
#include <Windows.h>
#include <stddef.h>

struct BgmSoundBufferView;
struct BgmSoundBufferVtable
{
    void *unknown000[4];
    HRESULT (__stdcall *getCurrentPosition)(BgmSoundBufferView *, DWORD *, DWORD *);
    void *unknown014[4];
    HRESULT (__stdcall *getStatus)(BgmSoundBufferView *, DWORD *);
    void *initialize;
    HRESULT (__stdcall *lock)(BgmSoundBufferView *, DWORD, DWORD, void **, DWORD *, void **, DWORD *, DWORD);
    HRESULT (__stdcall *play)(BgmSoundBufferView *, DWORD, DWORD, DWORD);
    HRESULT (__stdcall *setCurrentPosition)(BgmSoundBufferView *, DWORD);
    void *setFormat;
    HRESULT (__stdcall *setVolume)(BgmSoundBufferView *, LONG);
    void *setPan, *setFrequency;
    HRESULT (__stdcall *stop)(BgmSoundBufferView *);
    HRESULT (__stdcall *unlock)(BgmSoundBufferView *, void *, DWORD, void *, DWORD);
    HRESULT (__stdcall *restore)(BgmSoundBufferView *);
};
struct BgmSoundBufferView
{
    const BgmSoundBufferVtable *vtable;
};

struct BgmStreamFormatView
{
    unsigned char unknown000[0x10];
    LONG dataOffset;
    unsigned char unknown014[4];
    LONG loopOffset;
    LONG dataSize;
    unsigned char unknown020[0xe];
    WORD bitsPerSample;
};

struct BgmStreamView
{
    unsigned char unknown000[8];
    DWORD bytesRemaining;
    unsigned char unknown00c[0x20];
    DWORD clipBytes;
    unsigned char unknown030[0x48];
    int storageMode;
    int memoryBacked;
    const unsigned char *data;
    const unsigned char *readHead;
    DWORD dataSize;
    HANDLE file;
    const BgmStreamFormatView *format;

    HRESULT ReadBgmStream(void *destination, DWORD size, DWORD *read);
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
    DWORD bufferSize;
    BgmStreamView *stream;
    unsigned int bufferCount;
    int fadeRemaining, fadeLength, fadeMode;
    int unknown020, loopPlayback, unknown028, unknown02c;
    int playing, unknown034;
    unsigned char unknown038[0x28];
    DWORD lastPlayCursor, playedBytes, lockCursor;
    int draining;
    DWORD segmentSize;

    BgmSoundBufferView *FirstBuffer();
    HRESULT RefillBuffer(BgmSoundBufferView *buffer, int repeat);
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
typedef char BgmStreamBackingOffset[(offsetof(BgmStreamView, memoryBacked) == 0x7c) ? 1 : -1];
typedef char BgmStreamFormatOffset[(offsetof(BgmStreamView, format) == 0x90) ? 1 : -1];
typedef char BgmBitsPerSampleOffset[(offsetof(BgmStreamFormatView, bitsPerSample) == 0x2e) ? 1 : -1];
typedef char BgmFadeRemainingOffset[(offsetof(BgmFadePlayerView, fadeRemaining) == 0x14) ? 1 : -1];
typedef char BgmFadeModeOffset[(offsetof(BgmFadePlayerView, fadeMode) == 0x1c) ? 1 : -1];
typedef char BgmPlayCursorOffset[(offsetof(BgmFadePlayerView, lastPlayCursor) == 0x60) ? 1 : -1];
