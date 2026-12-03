#include "CurvedLaserCapture.hpp"
#include <string.h>

extern const CurvedLaserCaptureVtable g_LaserCurveInfVtable;

__forceinline CurvedLaserConfigView::CurvedLaserConfigView(LaserDataCaptureView &owner)
{
    owner.vtable = &g_LaserCurveInfVtable;
    memset(this, 0, sizeof(*this));
}

CurvedLaserCaptureView::CurvedLaserCaptureView() : config(base)
{
}
