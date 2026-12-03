#pragma once
#include "BgmFade.hpp"

struct PausableBgmStreamView
{
    BgmStreamView stream;
    DWORD unknown094;
    DWORD pausePosition;
};

typedef char BgmPausePositionOffset[(offsetof(PausableBgmStreamView, pausePosition) == 0x98) ? 1 : -1];

HRESULT __stdcall PauseBgmPlayback(BgmFadePlayerView *player);
