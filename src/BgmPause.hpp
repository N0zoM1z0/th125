#pragma once
#include "BgmFade.hpp"

struct PausableBgmStreamView
{
    BgmStreamView stream;
    const char *filename;
    DWORD pausePosition;
};

typedef char BgmStreamFilenameOffset[(offsetof(PausableBgmStreamView, filename) == 0x94) ? 1 : -1];
typedef char BgmPausePositionOffset[(offsetof(PausableBgmStreamView, pausePosition) == 0x98) ? 1 : -1];

HRESULT __stdcall PauseBgmPlayback(BgmFadePlayerView *player);
