#include "CurvedLaserRelease.hpp"

typedef int (__fastcall *ReleaseSlot)(CurvedLaserCaptureView *);
ReleaseSlot volatile g_CurvedLaserReleaseSlot = &ReleaseCurvedLaser;

extern "C" int __stdcall CurvedLaserReleaseProbe(CurvedLaserCaptureView *laser)
{
    return g_CurvedLaserReleaseSlot(laser);
}
