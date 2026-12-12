#include "LineLaserDirection.hpp"
#include "StageTween.hpp"

typedef int (LineLaserDirectionView::*DirectionSlot)();
DirectionSlot volatile g_LineDirectionSlot = &LineLaserDirectionView::DecelerateAndTurn;
extern "C" int __stdcall LineLaserDirectionProbe(LineLaserDirectionView *laser, StageTimerView *timer)
{
    if (laser) return (laser->*g_LineDirectionSlot)();
    return AdvanceStageTimer(timer);
}
