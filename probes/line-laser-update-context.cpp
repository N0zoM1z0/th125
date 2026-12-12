#include "LineLaserUpdate.hpp"
#include "InfiniteLaserUpdate.hpp"
#include "LaserPlayerContact.hpp"
#include "StageTween.hpp"
#include "StageTimerAdd.hpp"

typedef int (LineLaserUpdateView::*LineUpdateSlot)();
LineUpdateSlot volatile g_LineUpdateSlot = &LineLaserUpdateView::Update;

extern "C" int __stdcall LaserPlayerContactProbe(const CameraVector *, float, float, float,
    InfiniteLaserUpdateView *, StageTimerView *, int);

extern "C" int __stdcall LineLaserUpdateProbe(LineLaserUpdateView *line,
    InfiniteLaserUpdateView *infinite, StageTimerView *timer,
    const CameraVector *position, float angle, float width, float length, int kind)
{
    if (kind == 0)
        return (line->*g_LineUpdateSlot)();
    if (kind == 1)
        return AdvanceStageTimer(timer);
    return LaserPlayerContactProbe(position, angle, width, length, infinite, timer, kind - 2);
}
