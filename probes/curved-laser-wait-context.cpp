#include "CurvedLaserWait.hpp"
#include "StageTimerAdd.hpp"

typedef int (CurvedLaserWaitView::*WaitSlot)();
WaitSlot volatile g_CurvedWaitSlot = &CurvedLaserWaitView::Wait;

extern "C" int __stdcall CurvedWaitProbe(CurvedLaserWaitView *laser,
    StageTimerView *timer, float amount, int kind)
{
    if (kind == 0)
        return (laser->*g_CurvedWaitSlot)();
    return AddStageTimer(timer, amount);
}
