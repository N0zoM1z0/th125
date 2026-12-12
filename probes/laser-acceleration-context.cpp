#include "LaserAcceleration.hpp"
#include "StageTween.hpp"

typedef int (LineLaserAccelerationView::*LineAccelerationSlot)();
typedef int (CurvedLaserAccelerationView::*CurvedAccelerationSlot)();
LineAccelerationSlot volatile g_LineAccelerationSlot = &LineLaserAccelerationView::Accelerate;
CurvedAccelerationSlot volatile g_CurvedAccelerationSlot = &CurvedLaserAccelerationView::Accelerate;

extern "C" int __stdcall LaserAccelerationProbe(LineLaserAccelerationView *line,
    CurvedLaserAccelerationView *curve, StageTimerView *timer, int kind)
{
    if (kind == 0) return (line->*g_LineAccelerationSlot)();
    if (kind == 1) return (curve->*g_CurvedAccelerationSlot)();
    return AdvanceStageTimer(timer);
}
