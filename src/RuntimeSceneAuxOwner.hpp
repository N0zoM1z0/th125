#pragma once
#include "CallbackTask.hpp"

// Only the task prefix and complete allocation size are established here.
struct RuntimeSceneAuxOwnerView
{
    unsigned int flags, unknown004;
    CallbackTaskView *tickTask, *drawTask;
    unsigned char unknown010[0x1bc - 0x10];
};
typedef char RuntimeSceneAuxOwnerSize[(sizeof(RuntimeSceneAuxOwnerView) == 0x1bc) ? 1 : -1];
extern RuntimeSceneAuxOwnerView *g_RuntimeSceneAuxOwner;
void __stdcall DestroyRuntimeSceneAuxContents(RuntimeSceneAuxOwnerView *owner);
