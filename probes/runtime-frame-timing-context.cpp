#include "RuntimeFrameTiming.hpp"
#include "SceneClock.hpp"

extern "C" int __stdcall RuntimeFrameTimingProbe()
{
    return UpdateRuntimeFrameTiming() + static_cast<int>(ReadSceneClock());
}
