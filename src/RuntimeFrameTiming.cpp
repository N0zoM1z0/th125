#include "RuntimeFrameTiming.hpp"
#include "SceneLifecycle.hpp"
#include "SceneClock.hpp"

namespace
{
struct FrameTimingRuntimeView
{
    unsigned char unknown000[0x1e6];
    unsigned char frameSkip;
};
}

// A one-second FPS sample also contributes to the current record's
// elapsed-frame and ideal-frame totals outside the paused states.
int UpdateRuntimeFrameTiming()
{
    RuntimeFrameTimingView *time = g_RuntimeFrameTiming;
    double now = ReadSceneClock();
    if (now < time->sampleTime) time->sampleTime = now;
    double elapsed = now - time->sampleTime;
    if (elapsed >= 1.0)
    {
        time->sampleTime += elapsed;
        time->fps = static_cast<float>(time->frames / elapsed);
        if (time->fps > 65.0f) ++time->fastWindows;
        else time->fastWindows = 0;
        if (g_SceneController)
        {
            if (!(g_SceneController->flags & 0x14))
            {
                time->limit += 60.0;
                if (time->fps > 57.0) time->elapsed += 60.0;
                else time->elapsed += time->fps;
            }
            g_SceneController->flags &= ~0x80u;
        }
        time->frames = 0;
    }
    time->frames += reinterpret_cast<FrameTimingRuntimeView &>(g_MainRuntime).frameSkip + 1;
    return 1;
}
