#pragma once
#include "BgmFade.hpp"

struct BgmWorkerPumpView
{
    BgmFadePlayerView player;
    unsigned char unknown074[0x78 - sizeof(BgmFadePlayerView)];
    int pumping;
};

typedef char BgmWorkerPumpingOffset[(offsetof(BgmWorkerPumpView, pumping) == 0x78) ? 1 : -1];

extern HANDLE g_BgmWorkerWakeEvent;
DWORD WINAPI RunBgmWorkerThread(void *context);
