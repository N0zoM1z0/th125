#pragma once
#include "BgmFade.hpp"

HRESULT __stdcall ReadBgmStream(BgmStreamView *stream, DWORD size, void *destination, DWORD *read);
HRESULT __stdcall SeekBgmStream(BgmStreamView *stream, LONG offset, bool useLoopOffset);

extern LONG g_BgmStreamFileBase;
