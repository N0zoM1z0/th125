#include "CurvedLaserInitialize.hpp"

typedef int (CurvedLaserInitializationView::*CurveInitializeSlot)(const CurvedLaserConfigView *);
CurveInitializeSlot volatile g_CurveInitializeSlot = &CurvedLaserInitializationView::Initialize;

extern "C" int __stdcall CurvedLaserInitializeProbe(
    CurvedLaserInitializationView *laser, const CurvedLaserConfigView *config)
{
    return (laser->*g_CurveInitializeSlot)(config);
}
