#pragma once
#include "MainRuntime.hpp"

struct RuntimeFrameDelayTuning
{
    int maximumMs, delayMs, consecutiveOverestimates;
};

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
    unsigned char unknown2070[4];
    int estimatedDelayMs, delayMode;
    RuntimeFrameDelayTuning delayTuning[4];
};
#pragma pack(pop)

typedef char FramePacingCounterOffset[(offsetof(RuntimeFramePacingView, drawCounter) == 0x14) ? 1 : -1];
typedef char FramePacingStartOffset[(offsetof(RuntimeFramePacingView, frameStart) == 0x2040) ? 1 : -1];
typedef char FramePacingPresentOffset[(offsetof(RuntimeFramePacingView, lastPresent) == 0x2060) ? 1 : -1];
typedef char FramePacingDelayOffsets[(offsetof(RuntimeFramePacingView, estimatedDelayMs) == 0x2074 &&
    offsetof(RuntimeFramePacingView, delayTuning) == 0x207c && sizeof(RuntimeFrameDelayTuning) == 12) ? 1 : -1];

extern const double g_RuntimeFrameInterval;
void __stdcall PresentRuntimeFramePaced(RuntimeFramePacingView *self);
void __stdcall PresentRuntimeFrameFixed(RuntimeFramePacingView *self);
int __stdcall DispatchRuntimeFrame(RuntimeFramePacingView *self);
int __stdcall DispatchRuntimeFrameFixed(RuntimeFramePacingView *self);
int __stdcall DispatchRuntimeFrameUnpaced(RuntimeFramePacingView *self);
void __stdcall PresentRuntimeDevice(MainRuntimeView *self);
