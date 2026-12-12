#include "LaserPlayerContact.hpp"
#include "InfiniteLaserUpdate.hpp"
#include "StageTimer.hpp"

extern "C" int __stdcall InfiniteLaserUpdateProbe(InfiniteLaserUpdateView *,
    StageTimerView *, int, float, int);

extern "C" int __stdcall LaserPlayerContactProbe(const CameraVector *origin,
    float angle, float width, float length, InfiniteLaserUpdateView *laser,
    StageTimerView *timer, int kind)
{
    if (kind)
        return InfiniteLaserUpdateProbe(laser, timer, kind, angle, kind - 1);
    return ClassifyLaserPlayerContact(origin, angle, width, length);
}
