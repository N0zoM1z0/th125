#include "CurvedLaserDirection.hpp"
#include "StageTween.hpp"

typedef int (CurvedLaserDirectionView::*DirectionSlot)();
DirectionSlot volatile g_CurveDirectionSlot = &CurvedLaserDirectionView::DecelerateAndTurn;
extern "C" int __stdcall CurvedLaserDirectionProbe(CurvedLaserDirectionView *laser, StageTimerView *timer)
{
    if (laser) return (laser->*g_CurveDirectionSlot)();
    return AdvanceStageTimer(timer);
}
