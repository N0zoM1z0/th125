#pragma once
#include "BgmBufferRebuild.hpp"
#include "BgmTrackLookup.hpp"

struct BgmSoundDevice;

// Partial views of the same audio manager and runtime used by the command queue.
struct BgmTrackDeviceView
{
    int ready;
    unsigned char unknown004[0xc];
    BgmSoundDevice *device;
    DWORD threadId;
    HANDLE thread;
    unsigned char unknown01c[0x1880 - 0x1c];
    const BgmStreamFormatView *formats[16];
    void *trackAllocations[16];
    const unsigned char *pcm[16];
    DWORD pcmBytes[16];
    int activeTrack;
    const BgmTrackView *tracks;
    unsigned char unknown1988[0x4268 - 0x1988];
    char names[16][256];
    char archivePath[256];
};

struct BgmTrackSettingsView
{
    unsigned char prefix[0x58];
    void *threadContext;
    unsigned char unknown05c[0x1e3 - 0x5c];
    unsigned char bgmEnabled;
    unsigned char effectsEnabled;
    unsigned char unknown1e5[0x200 - 0x1e5];
    unsigned char bgmFlags;
};

typedef char BgmTrackDeviceOffset[(offsetof(BgmTrackDeviceView, device) == 0x10) ? 1 : -1];
typedef char BgmTrackAllocationsOffset[(offsetof(BgmTrackDeviceView, trackAllocations) == 0x18c0) ? 1 : -1];
typedef char BgmTrackTableOffset[(offsetof(BgmTrackDeviceView, tracks) == 0x1984) ? 1 : -1];
typedef char BgmTrackNamesOffset[(offsetof(BgmTrackDeviceView, names) == 0x4268) ? 1 : -1];
typedef char BgmTrackArchivePathOffset[(offsetof(BgmTrackDeviceView, archivePath) == 0x5268) ? 1 : -1];

int __stdcall PreloadBgmTrack(const char *name, int slot);
int __stdcall LaunchBgmTrack(int slot);
