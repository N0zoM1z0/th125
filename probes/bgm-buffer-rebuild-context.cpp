// Compile-only rebuild command, guarded by the dispatcher's pumping check.
#include "BgmBufferRebuild.hpp"
#include "BgmWorkerThread.hpp"

extern "C" HRESULT __stdcall BgmBufferRebuildProbe(BgmWorkerPumpView *worker)
{
    if (!worker->pumping)
        return RebuildBgmBuffers(&worker->player);
    return S_FALSE;
}
