#include "SceneClock.hpp"
#include <mmsystem.h>

double ReadSceneClock()
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[5]);
        ++g_MainRuntime.criticalDepth[5];
    }
    SceneClockRuntimeView *clock = reinterpret_cast<SceneClockRuntimeView *>(&g_MainRuntime);
    if (clock->frequency.QuadPart)
    {
        LARGE_INTEGER now;
        QueryPerformanceCounter(&now);
        double elapsed = static_cast<double>(now.QuadPart - clock->origin.QuadPart) /
            static_cast<double>(clock->frequency.QuadPart);
        if (elapsed < g_SceneClockMinimum) g_SceneClockMinimum = elapsed;
        if (g_MainRuntime.flags & 0x8000)
        {
            LeaveCriticalSection(&g_MainRuntime.criticalSections[5]);
            --g_MainRuntime.criticalDepth[5];
        }
        return elapsed - g_SceneClockMinimum;
    }
    double now = static_cast<double>(timeGetTime());
    if (now < g_SceneClockMinimum) g_SceneClockMinimum = now;
    double elapsed = (now - g_SceneClockMinimum * 1000.0) / 1000.0;
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[5]);
        --g_MainRuntime.criticalDepth[5];
    }
    return elapsed;
}
