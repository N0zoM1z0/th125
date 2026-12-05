#include "SceneClock.hpp"
#include <mmsystem.h>

// Same shape as TH12's exact GetFrameClockSeconds: one double is reused for
// the counter quotient and the millisecond fallback.
double ReadSceneClock()
{
    double seconds;
    LARGE_INTEGER counter;
    SceneClockRuntimeView *clock = reinterpret_cast<SceneClockRuntimeView *>(&g_MainRuntime);

    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[5]);
        ++g_MainRuntime.criticalDepth[5];
    }

    if (clock->frequency.QuadPart != 0)
    {
        QueryPerformanceCounter(&counter);
        seconds = double(counter.QuadPart - clock->origin.QuadPart) /
                  double(clock->frequency.QuadPart);
        if (g_SceneClockMinimum > seconds)
            g_SceneClockMinimum = seconds;

        if (g_MainRuntime.flags & 0x8000)
        {
            LeaveCriticalSection(&g_MainRuntime.criticalSections[5]);
            --g_MainRuntime.criticalDepth[5];
        }
        return seconds - g_SceneClockMinimum;
    }

    seconds = timeGetTime();
    if (seconds < g_SceneClockMinimum)
        g_SceneClockMinimum = seconds;
    seconds = (seconds - g_SceneClockMinimum * 1000.0) / 1000.0;
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[5]);
        --g_MainRuntime.criticalDepth[5];
    }
    return seconds;
}
