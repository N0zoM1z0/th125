#pragma once
#include <Windows.h>
#include <stddef.h>

// Physical thread-control view; creation and opaque fields remain open.
struct RuntimeThreadView
{
    unsigned int unknown000;
    HANDLE handle;
    unsigned int threadId;
    int exitRequested, active;
    unsigned int unknown014;
    void *context;

    void Stop();
};

typedef char RuntimeThreadHandleOffset[(offsetof(RuntimeThreadView, handle) == 4) ? 1 : -1];
typedef char RuntimeThreadExitOffset[(offsetof(RuntimeThreadView, exitRequested) == 0xc) ? 1 : -1];
typedef char RuntimeThreadContextOffset[(offsetof(RuntimeThreadView, context) == 0x18) ? 1 : -1];
typedef char RuntimeThreadSize[(sizeof(RuntimeThreadView) == 0x1c) ? 1 : -1];
