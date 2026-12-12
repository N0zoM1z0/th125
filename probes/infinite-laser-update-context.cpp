#include "InfiniteLaserUpdate.hpp"
#include "StageTween.hpp"
#include "StageTimerAdd.hpp"

typedef int (InfiniteLaserUpdateView::*InfiniteUpdateSlot)();
InfiniteUpdateSlot volatile g_InfiniteUpdateSlot = &InfiniteLaserUpdateView::Update;

extern "C" int __stdcall InfiniteLaserUpdateProbe(InfiniteLaserUpdateView *laser,
    StageTimerView *timer, int frame, float offset, int kind)
{
    if (!kind) return (laser->*g_InfiniteUpdateSlot)();
    SetStageTimer(timer, frame);
    return AddStageTimer(timer, offset);
}
