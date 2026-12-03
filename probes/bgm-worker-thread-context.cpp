// Compile-only thread entry creation corresponding to the two native loaders.
#include "BgmWorkerThread.hpp"

extern "C" HANDLE __stdcall BgmWorkerThreadProbe(void *context, DWORD *id)
{
    return CreateThread(0, 0, RunBgmWorkerThread, context, 0, id);
}
