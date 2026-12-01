#include "RuntimeWorker.hpp"

int __stdcall StartRuntimeWorker(MainRuntimeView *runtime, RuntimeThreadProcedure entry)
{
    if (runtime->flags & 0x8000)
    {
        EnterCriticalSection(&runtime->criticalSections[6]);
        ++runtime->criticalDepth[6];
    }
    reinterpret_cast<RuntimeThreadView *>(reinterpret_cast<unsigned char *>(runtime) + 0x7f0)->Start(entry, 0);
    if (runtime->flags & 0x8000)
    {
        LeaveCriticalSection(&runtime->criticalSections[6]);
        --runtime->criticalDepth[6];
    }
    return 0;
}
