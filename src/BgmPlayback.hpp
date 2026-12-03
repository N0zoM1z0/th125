#pragma once
#include "BgmFade.hpp"

HRESULT __stdcall RestoreBgmBuffer(BgmSoundBufferView *buffer, int *restored);
BgmSoundBufferView *__stdcall FindIdleBgmBuffer(BgmFadePlayerView *player);
HRESULT __stdcall RewindBgmBuffers(BgmFadePlayerView *player);
HRESULT __stdcall PlayBgmLooped(BgmFadePlayerView *player);
HRESULT __stdcall PrimeBgmStream(BgmFadePlayerView *player);
HRESULT __stdcall PumpBgmStream(BgmFadePlayerView *player);
