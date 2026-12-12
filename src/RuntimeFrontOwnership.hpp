#pragma once
#include "RuntimeFront.hpp"
#include <string.h>

// Actual virtual thread lifetime, with the same physical fields as the
// previously recovered non-owning thread view.
struct RuntimeOwnedThread
{
    RuntimeOwnedThread() : handle(0), threadId(0), exitRequested(0), active(0) {}
    virtual ~RuntimeOwnedThread()
    {
        reinterpret_cast<RuntimeThreadView *>(this)->Stop();
    }
    HANDLE handle;
    unsigned int threadId;
    int exitRequested, active;
    unsigned int unknown014;
    RuntimeThreadProcedure procedure;
};
typedef char RuntimeOwnedThreadSize[(sizeof(RuntimeOwnedThread) == sizeof(RuntimeThreadView)) ? 1 : -1];

struct RuntimeFrontOwnedStorage
{
    unsigned int flags, unknown004;
    CallbackTaskView *tickTask, *drawTask;
    RuntimeOwnedThread loader;
    unsigned int unknown02c;
    CreatedAnimationVmView vm;
    AnimationVmId animationId;
    AnimationDocumentView *animation;
    int animationState, overlayState, frame;

    RuntimeFrontOwnedStorage()
    {
        memset(this, 0, sizeof(*this));
        flags |= 2;
        g_RuntimeFront = reinterpret_cast<RuntimeFrontView *>(this);
    }
    ~RuntimeFrontOwnedStorage();
};
typedef char RuntimeFrontOwnedSize[(sizeof(RuntimeFrontOwnedStorage) == 0x500) ? 1 : -1];
typedef char RuntimeFrontOwnedVmOffset[(offsetof(RuntimeFrontOwnedStorage, vm) == 0x30) ? 1 : -1];

RuntimeFrontView *CreateRuntimeFront();
