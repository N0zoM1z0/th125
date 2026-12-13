#pragma once
#include "StageTimer.hpp"
#include <stddef.h>

namespace EnemyPhoto
{
struct ActorPair
{
    float x, y;
    ActorPair() {}
    ActorPair(float xValue, float yValue) : x(xValue), y(yValue) {}
};

struct ActorPairTween
{
    ActorPair initial, target, firstControl, secondControl;
    StageTimerView time;
    int duration, mode;
    ActorPair Step();
    float Factor();
};

typedef char ActorPairTweenLayout[(sizeof(ActorPairTween) == 0x3c &&
    offsetof(ActorPairTween, time) == 0x20 && offsetof(ActorPairTween, duration) == 0x34) ? 1 : -1];
}
