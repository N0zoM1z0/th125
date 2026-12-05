#include "Random.hpp"
#include "MainRuntime.hpp"

// One step of the shared 16-bit generator under runtime lock 10.
unsigned short __stdcall NextRandom16(TextRandomStateView *state)
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[10]);
        ++g_MainRuntime.criticalDepth[10];
    }

    ++state->calls;
    unsigned short value = (state->seed ^ 0x9630) - 0x6553;
    state->seed = (value >> 14) + (value << 2);

    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[10]);
        --g_MainRuntime.criticalDepth[10];
    }
    return state->seed;
}
