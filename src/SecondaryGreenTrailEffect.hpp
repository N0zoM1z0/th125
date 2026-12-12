#pragma once
#include "AnimationCreation.hpp"

struct SecondaryGreenTrailPoint
{
    float x, y;
};

union SecondaryGreenTrailColor
{
    unsigned int value;
    struct { unsigned char blue, green, red, alpha; } bytes;
};

struct SecondaryGreenTrailEffectView
{
    SecondaryGreenTrailPoint points[16];
    SecondaryGreenTrailColor colors[16];
    float angle;
    StageTimerView time;
};
typedef char SecondaryGreenTrailLayout[(
    sizeof(SecondaryGreenTrailPoint) == 8 &&
    sizeof(SecondaryGreenTrailColor) == 4 &&
    offsetof(SecondaryGreenTrailEffectView, colors) == 0x80 &&
    offsetof(SecondaryGreenTrailEffectView, angle) == 0xc0 &&
    offsetof(SecondaryGreenTrailEffectView, time) == 0xc4 &&
    sizeof(SecondaryGreenTrailEffectView) == 0xd8) ? 1 : -1];

typedef int (__fastcall *SecondaryGreenTrailInitializer)(CreatedAnimationVmView *, const CameraVector *);
int __fastcall InitializeSecondaryGreenTrailEffect(CreatedAnimationVmView *vm, const CameraVector *position);
