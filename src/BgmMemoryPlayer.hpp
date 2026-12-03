#pragma once
#include "SoundPlayerOwner.hpp"

HRESULT __stdcall CreateMemoryBgmPlayer(CStreamingSound **out, const unsigned char *pcm,
    BgmDirectSoundView **device, DWORD pcmBytes, const BgmStreamFormatView *format,
    GUID algorithm, DWORD segmentSize, HANDLE event);
