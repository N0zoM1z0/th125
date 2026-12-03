#pragma once
#include "BgmFade.hpp"

HRESULT __stdcall ReadBgmStream(BgmStreamView *stream, DWORD size, void *destination, DWORD *read);

extern LONG g_BgmStreamFileBase;
