#include "RuntimeFrameTiming.hpp"
#include "DebugText.hpp"
int __stdcall DrawRuntimeFrameRate(const RuntimeFrameTimingView *time);
int __fastcall RuntimeFrameTimingDrawCallback(void *context);
extern "C" int __stdcall RuntimeFrameRateProbe(RuntimeFrameTimingView *time, bool callback)
{
    if (callback) return RuntimeFrameTimingDrawCallback(time);
    return DrawRuntimeFrameRate(time);
}
