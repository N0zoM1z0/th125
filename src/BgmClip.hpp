#pragma once
#include "BgmPause.hpp"

HRESULT __stdcall OpenBgmStreamFile(PausableBgmStreamView *stream, const char *filename,
    const BgmStreamFormatView *format);
HRESULT __stdcall LoadBgmClipAt(PausableBgmStreamView *stream, const BgmStreamFormatView *format,
    LONG position);
HRESULT __stdcall ResumeBgmPlayback(BgmFadePlayerView *player);
void __cdecl TraceBgmStream(const char *format, ...);
