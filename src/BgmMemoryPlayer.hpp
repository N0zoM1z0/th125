#pragma once
#include "SoundPlayerOwner.hpp"

struct BgmSoundDevice
{
    BgmDirectSoundView *directSound;

    HRESULT CreateMemoryBgmPlayer(CStreamingSound **out, const unsigned char *pcm,
        DWORD pcmBytes, const BgmStreamFormatView *format, GUID algorithm,
        unsigned int notifyCount, DWORD segmentSize, HANDLE event);
};
