#include "LaserManagerLifecycle.hpp"

namespace
{
struct LaserTransitionVtable
{
    void *otherMethods[5];
    int (__thiscall *transition)(LaserDataCaptureView *, int, int);
};
}

// Reset the capture timer and clear the protection gate before asking each
// active list member to transition. Save the next link before the virtual
// call, which can modify the list.
int ResetAndTransitionLasers()
{
    PlayerCameraLaserScoreView *manager = g_PlayerCameraLaserScore;
    for (LaserDataCaptureView *laser = manager->sentinel.next; laser;)
    {
        LaserDataCaptureView *next = laser->next;
        StageTimerView &timer = laser->timer438;
        if (!(timer.flags & 1))
        {
            timer.fraction = 0.0f;
            timer.current = 0;
            timer.previous = -999999;
            timer.scale = &g_AnimationTimeScale;
            timer.flags |= 1;
        }
        timer.current = 0;
        timer.fraction = 0.0f;
        timer.previous = -1;
        int (__thiscall *transition)(LaserDataCaptureView *, int, int) =
            reinterpret_cast<const LaserTransitionVtable *>(laser->vtable)->transition;
        laser->captureGate = 0;
        transition(laser, 1, 0);
        laser = next;
    }
    return 0;
}
