#pragma once
#include "AnimationCreation.hpp"

// Physical manager fields used by removal; intervening storage is opaque.
struct AnimationVmRemovalManagerView
{
    unsigned char unknown000[0xbc];
    CreatedAnimationVmView slots[4096];
    unsigned char occupied[4096];
    int cursor;
    unsigned char unknown4bd0c0[0x88d6c0 - 0x4bd0c0];
    CreatedAnimationLinkView *activeHead, *activeTail;
    CreatedAnimationLinkView *secondaryHead, *secondaryTail;

    int RemoveVm(CreatedAnimationVmView *vm);
};

typedef char AnimationRemovalOccupiedOffset[(offsetof(AnimationVmRemovalManagerView, occupied) == 0x4bc0bc) ? 1 : -1];
typedef char AnimationRemovalActiveOffset[(offsetof(AnimationVmRemovalManagerView, activeHead) == 0x88d6c0) ? 1 : -1];
