#pragma once
#include "MainRuntime.hpp"

#pragma pack(push,4)
struct RuntimeFramePacingView
{
    HWND window;
    BOOL quitRequested;
    HINSTANCE instance;
    unsigned char unknown00c[4];
    int fullscreenCursorState;
    signed char drawCounter;
    unsigned char unknown015[0x2040 - 0x15];
    double frameStart, previousFrameStart, frameDeadline;
    unsigned char unknown2058[8];
    double lastPresent, beforePresent;
};
#pragma pack(pop)

typedef char FramePacingCounterOffset[(offsetof(RuntimeFramePacingView, drawCounter) == 0x14) ? 1 : -1];
typedef char FramePacingStartOffset[(offsetof(RuntimeFramePacingView, frameStart) == 0x2040) ? 1 : -1];
typedef char FramePacingPresentOffset[(offsetof(RuntimeFramePacingView, lastPresent) == 0x2060) ? 1 : -1];

void __stdcall PresentRuntimeFramePaced(RuntimeFramePacingView *self);
int __stdcall DispatchRuntimeFrame(RuntimeFramePacingView *self);
void __stdcall PresentRuntimeDevice(MainRuntimeView *self);
