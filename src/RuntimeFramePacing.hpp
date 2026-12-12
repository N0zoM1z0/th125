#pragma once
#include "MainRuntime.hpp"

#pragma pack(push,4)
struct RuntimeFramePacingView
{
    unsigned char unknown000[0x14];
    signed char drawCounter;
    unsigned char unknown015[0x2040 - 0x15];
    double frameStart;
    unsigned char unknown2048[0x18];
    double lastPresent, beforePresent;
};
#pragma pack(pop)

typedef char FramePacingStartOffset[(offsetof(RuntimeFramePacingView, frameStart) == 0x2040) ? 1 : -1];
typedef char FramePacingPresentOffset[(offsetof(RuntimeFramePacingView, lastPresent) == 0x2060) ? 1 : -1];

void __stdcall PresentRuntimeFramePaced(RuntimeFramePacingView *self);
int __stdcall DispatchRuntimeFrame(RuntimeFramePacingView *self);
void __stdcall PresentRuntimeDevice(MainRuntimeView *self);
