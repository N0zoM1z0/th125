#pragma once
#include "BgmMemoryPlayer.hpp"

// File-backed counterpart to the memory-backed streaming factory.
HRESULT __stdcall CreateFileBgmPlayer(BgmSoundDevice *device, CStreamingSound **out,
    const char *filename, GUID algorithm, DWORD segmentSize, HANDLE event, unsigned int notifyCount,
    const BgmStreamFormatView *format);
