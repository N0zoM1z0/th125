#pragma once
#include "BgmFade.hpp"

struct BgmWorkerView
{
    unsigned char unknown000[0x14];
    DWORD threadId;
    HANDLE thread;
    unsigned char unknown01c[0x5368 - 0x1c];
    BgmFadePlayerView *player;
    HANDLE workerResource;
};

HRESULT __stdcall StopBgmPlayback(BgmFadePlayerView *player, int closeStream);
void __stdcall ShutdownBgmWorker(BgmWorkerView *worker);

typedef char BgmWorkerPlayerOffset[(offsetof(BgmWorkerView, player) == 0x5368) ? 1 : -1];
typedef char BgmStreamFileOffset[(offsetof(BgmStreamView, file) == 0x8c) ? 1 : -1];
