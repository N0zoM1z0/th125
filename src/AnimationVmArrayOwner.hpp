#pragma once
#include "AnimationCreation.hpp"

// Physical view of the 0x4033B0 owner. Its nominal gameplay type is open.
struct AnimationVmArrayOwnerView
{
    unsigned int flags;
    unsigned char unknown004[0x24 - 4];
    CreatedAnimationTimerView timer0, timer1;
    unsigned char unknown04c[0x80 - 0x4c];
    CreatedAnimationTimerView timer2;
    unsigned char unknown094[0xcc - 0x94];
    CreatedAnimationTimerView timer3;
    unsigned char unknown0e0[0x118 - 0xe0];
    CreatedAnimationTimerView timer4;
    unsigned char unknown12c[0x1a4 - 0x12c];
    CreatedAnimationTimerView timer5;
    unsigned char unknown1b8[0x1cc - 0x1b8];
    CreatedAnimationVmView first[8];
    unsigned char unknown27ac[0x27d4 - 0x27ac];
    CreatedAnimationVmView second[3];
    unsigned char unknown3608[0x3618 - 0x3608];
    CreatedAnimationTimerView timer6;
    unsigned char unknown362c[0x377c - 0x362c];

    AnimationVmArrayOwnerView();
};

typedef char AnimationVmArrayFirstOffset[(offsetof(AnimationVmArrayOwnerView, first) == 0x1cc) ? 1 : -1];
typedef char AnimationVmArraySecondOffset[(offsetof(AnimationVmArrayOwnerView, second) == 0x27d4) ? 1 : -1];
typedef char AnimationVmArrayLastTimerOffset[(offsetof(AnimationVmArrayOwnerView, timer6) == 0x3618) ? 1 : -1];
typedef char AnimationVmArrayOwnerSize[(sizeof(AnimationVmArrayOwnerView) == 0x377c) ? 1 : -1];
