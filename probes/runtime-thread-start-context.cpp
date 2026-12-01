#include "RuntimeWorker.hpp"

extern "C" int __stdcall RuntimeThreadStartProbe(MainRuntimeView *runtime,
    RuntimeThreadView *thread, RuntimeThreadProcedure entry, void *parameter)
{
    thread->Start(entry, parameter);
    thread->StartSuspended(entry, parameter);
    thread->Resume();
    thread->Stop();
    return StartRuntimeWorker(runtime, entry);
}
