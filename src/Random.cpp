#include "Random.hpp"
#include "MainRuntime.hpp"

unsigned int __stdcall NextRandom32(TextRandomStateView *state)
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[10]);
        ++g_MainRuntime.criticalDepth[10];
    }
    unsigned short first = static_cast<unsigned short>((state->seed ^ 0x9630) - 0x6553);
    state->calls += 2;
    unsigned short rotated = static_cast<unsigned short>((first >> 14) + (first << 2));
    unsigned short second = static_cast<unsigned short>((rotated ^ 0x9630) - 0x6553);
    state->seed = static_cast<unsigned short>((second >> 14) + (second << 2));
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[10]);
        --g_MainRuntime.criticalDepth[10];
    }
    return (static_cast<unsigned int>(first) << 16) | second;
}
