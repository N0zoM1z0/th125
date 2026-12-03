#pragma once
#include <stddef.h>

struct BgmTrackView
{
    char name[16];
    unsigned char metadata[0x34 - 16];
};

struct BgmTrackDirectoryView
{
    unsigned char beforeTracks[0x1984];
    const BgmTrackView *tracks;
};

typedef char BgmTrackStride[(sizeof(BgmTrackView) == 0x34) ? 1 : -1];
typedef char BgmTrackDirectoryOffset[(offsetof(BgmTrackDirectoryView, tracks) == 0x1984) ? 1 : -1];

int __stdcall FindBgmTrackIndex(const BgmTrackDirectoryView *directory, const char *path);
