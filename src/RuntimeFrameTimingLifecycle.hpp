#pragma once
#include "RuntimeFrameTiming.hpp"
#include "CallbackTask.hpp"

struct RuntimeFrameTimingOwner : RuntimeFrameTimingView
{
    unsigned char unknown038[0x8c - 0x38];
    RuntimeFrameTimingOwner();
    ~RuntimeFrameTimingOwner();
};
typedef char RuntimeFrameTimingOwnerSize[(sizeof(RuntimeFrameTimingOwner) == 0x8c) ? 1 : -1];

int __fastcall RuntimeFrameTimingDrawCallback(void *context);
int __stdcall RegisterRuntimeFrameTiming(RuntimeFrameTimingOwner *time);
RuntimeFrameTimingOwner *CreateRuntimeFrameTiming();
void ReleaseRuntimeFrameTiming();
