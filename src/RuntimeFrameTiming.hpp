#pragma once
#include <stddef.h>

#pragma pack(push, 4)
struct RuntimeFrameTimingView
{
    unsigned char unknown000[0x14];
    double sampleTime;
    int fastWindows;
    unsigned int frames;
    double elapsed, limit;
    float fps;
};
#pragma pack(pop)

typedef char RuntimeFrameSampleOffset[(offsetof(RuntimeFrameTimingView, sampleTime) == 0x14) ? 1 : -1];
typedef char RuntimeFrameFpsOffset[(offsetof(RuntimeFrameTimingView, fps) == 0x34) ? 1 : -1];
extern RuntimeFrameTimingView *g_RuntimeFrameTiming;

int UpdateRuntimeFrameTiming();
