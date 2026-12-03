#include "StraightLaserConstruct.hpp"
#include <string.h>

extern const CurvedLaserCaptureVtable g_LaserLineInfVtable;
extern const CurvedLaserCaptureVtable g_LaserInfiniteInfVtable;

typedef char LineLaserSize[(sizeof(LineLaserView) == 0xfb4) ? 1 : -1];
typedef char LineLaserBodyOffset[(offsetof(LineLaserView, body) == 0x63c) ? 1 : -1];
typedef char LineLaserHeadOffset[(offsetof(LineLaserView, head) == 0xaf8) ? 1 : -1];
typedef char InfiniteLaserSize[(sizeof(InfiniteLaserView) == 0xfd8) ? 1 : -1];
typedef char InfiniteLaserBodyOffset[(offsetof(InfiniteLaserView, body) == 0x660) ? 1 : -1];
typedef char InfiniteLaserHeadOffset[(offsetof(InfiniteLaserView, head) == 0xb1c) ? 1 : -1];

__forceinline LineLaserConfigView::LineLaserConfigView(LaserDataCaptureView &owner)
{
    owner.vtable = &g_LaserLineInfVtable;
    memset(this, 0, sizeof(*this));
}

LineLaserView::LineLaserView() : config(base)
{
}

__forceinline InfiniteLaserConfigView::InfiniteLaserConfigView(LaserDataCaptureView &owner)
{
    owner.vtable = &g_LaserInfiniteInfVtable;
    memset(this, 0, sizeof(*this));
    default02c = 8.0f;
}

InfiniteLaserView::InfiniteLaserView() : config(base)
{
}
