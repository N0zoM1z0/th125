#include "BgmWorkerThread.hpp"
#include "BgmPlayback.hpp"

namespace
{
const DWORD WorkerMessages = 0x4bf; // Includes raw input; excludes sent messages.
}

DWORD WINAPI RunBgmWorkerThread(void *)
{
    // The owner can publish a different player while the worker is pumping.
    BgmFadePlayerView *volatile &publishedPlayer = g_BgmFadePlayer;
    MSG message;
    int finished = 0;
    do
    {
        DWORD result = MsgWaitForMultipleObjects(1, &g_BgmWorkerWakeEvent,
            FALSE, INFINITE, WorkerMessages);
        BgmFadePlayerView *player = publishedPlayer;
        if (!player)
            finished = 1;

        switch (result)
        {
        case WAIT_OBJECT_0:
            if (player && player->playing)
            {
                reinterpret_cast<BgmWorkerPumpView *>(player)->pumping = 1;
                PumpBgmStream(publishedPlayer);
                reinterpret_cast<BgmWorkerPumpView *>(publishedPlayer)->pumping = 0;
            }
            break;
        case WAIT_OBJECT_0 + 1:
            while (PeekMessageA(&message, 0, 0, 0, PM_REMOVE))
                if (message.message == WM_QUIT)
                    finished = 1;
            break;
        }
    } while (!finished);
    return 0;
}
