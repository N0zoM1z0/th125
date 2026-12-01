#pragma once
#include "AnimationVmRemoval.hpp"

// Optional update gate at 0x4B6898; nominal gameplay type is open.
struct AnimationUpdateGateView
{
    unsigned char unknown000[0x60];
    unsigned int flags;
};

extern AnimationUpdateGateView *g_AnimationUpdateGate;
