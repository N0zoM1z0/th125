#include "CurvedLaserCapture.hpp"

typedef int (CurvedLaserCaptureView::*CaptureSlot)(const CameraVector *,
    const CameraVector *, float, int, int);

// The native entry is reached through a virtual slot, not a direct-only call.
CaptureSlot volatile g_CurvedLaserCaptureProbeSlot = &CurvedLaserCaptureView::Capture;

extern "C" int __stdcall CurvedLaserCaptureProbe(CurvedLaserCaptureView *laser,
    const CameraVector *center, const CameraVector *extent, float angle, int rewards, int checkGate)
{
    return (laser->*g_CurvedLaserCaptureProbeSlot)(center, extent, angle, rewards, checkGate);
}
