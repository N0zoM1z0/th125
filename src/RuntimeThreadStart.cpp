#include "RuntimeThread.hpp"
#include <process.h>

void RuntimeThreadView::Start(RuntimeThreadProcedure entry, void *parameter)
{
    Stop();
    procedure = entry;
    active = 1;
    exitRequested = 0;
    handle = reinterpret_cast<HANDLE>(_beginthreadex(0, 0, entry, parameter, 0, &threadId));
}

void RuntimeThreadView::StartSuspended(RuntimeThreadProcedure entry, void *parameter)
{
    Stop();
    procedure = entry;
    active = 1;
    exitRequested = 0;
    handle = reinterpret_cast<HANDLE>(_beginthreadex(0, 0, entry, parameter, CREATE_SUSPENDED, &threadId));
}

void RuntimeThreadView::Resume()
{
    if (handle) ResumeThread(handle);
}
