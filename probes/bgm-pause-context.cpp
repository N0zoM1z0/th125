// Compile-only pause command guarded by the dispatcher's busy-player check.
#include "BgmPause.hpp"
#include "BgmWorkerThread.hpp"

extern "C" HRESULT __stdcall BgmPauseProbe(BgmWorkerPumpView *worker)
{
    if (!worker->pumping)
        return PauseBgmPlayback(&worker->player);
    return S_FALSE;
}
