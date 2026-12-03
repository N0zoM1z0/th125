#include "BgmStop.hpp"

extern "C" HRESULT __stdcall BgmStopProbe(BgmWorkerView *worker,
    BgmFadePlayerView *standalone, int closeStream)
{
    if (worker) ShutdownBgmWorker(worker);
    return StopBgmPlayback(standalone, closeStream);
}
