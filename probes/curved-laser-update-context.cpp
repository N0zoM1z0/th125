#include "CurvedLaserUpdate.hpp"

typedef int (CurvedLaserUpdateView::*CurveUpdateSlot)();
CurveUpdateSlot volatile g_CurveUpdateSlot = &CurvedLaserUpdateView::Update;

extern "C" int __stdcall CurvedLaserUpdateProbe(CurvedLaserUpdateView *laser)
{
    return (laser->*g_CurveUpdateSlot)();
}
