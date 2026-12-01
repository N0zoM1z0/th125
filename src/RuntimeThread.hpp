#pragma once
#include <Windows.h>
#include <stddef.h>

typedef unsigned int (__stdcall *RuntimeThreadProcedure)(void *parameter);

// Physical thread-control view; nominal class/callback boundaries remain open.
struct RuntimeThreadView
{
    const void *vtable;
    HANDLE handle;
    unsigned int threadId;
    int exitRequested, active;
    unsigned int unknown014;
    RuntimeThreadProcedure procedure;

    void Stop();
    void Start(RuntimeThreadProcedure entry, void *parameter);
    void StartSuspended(RuntimeThreadProcedure entry, void *parameter);
    void Resume();
};

typedef char RuntimeThreadHandleOffset[(offsetof(RuntimeThreadView, handle) == 4) ? 1 : -1];
typedef char RuntimeThreadExitOffset[(offsetof(RuntimeThreadView, exitRequested) == 0xc) ? 1 : -1];
typedef char RuntimeThreadProcedureOffset[(offsetof(RuntimeThreadView, procedure) == 0x18) ? 1 : -1];
typedef char RuntimeThreadSize[(sizeof(RuntimeThreadView) == 0x1c) ? 1 : -1];
