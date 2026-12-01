#pragma once
#include "AnimationCreation.hpp"

// Physical manager fields used by VM lifecycle; intervening storage is opaque.
struct AnimationVmRemovalManagerView
{
    unsigned char unknown000[0xb8];
    int updateCount;
    CreatedAnimationVmView slots[4096];
    unsigned char occupied[4096];
    int cursor;
    unsigned char unknown4bd0c0[0x4bd180 - 0x4bd0c0];
    CreatedAnimationVmView standalone;
    unsigned char unknown4bd63c[0x88d6c0 - 0x4bd63c];
    CreatedAnimationLinkView *activeHead, *activeTail;
    CreatedAnimationLinkView *secondaryHead, *secondaryTail;
    CreatedAnimationVmView layers[33];

    ~AnimationVmRemovalManagerView();
    int RemoveVm(CreatedAnimationVmView *vm);
    int UpdateActive();
    int UpdateSecondary();
    int TickActive();
    int TickSecondary();
};

typedef char AnimationRemovalOccupiedOffset[(offsetof(AnimationVmRemovalManagerView, occupied) == 0x4bc0bc) ? 1 : -1];
typedef char AnimationRemovalActiveOffset[(offsetof(AnimationVmRemovalManagerView, activeHead) == 0x88d6c0) ? 1 : -1];
typedef char AnimationManagerLayersOffset[(offsetof(AnimationVmRemovalManagerView, layers) == 0x88d6d0) ? 1 : -1];
typedef char AnimationManagerUpdateCountOffset[(offsetof(AnimationVmRemovalManagerView, updateCount) == 0xb8) ? 1 : -1];
typedef char AnimationManagerLayerPrefixSize[(sizeof(AnimationVmRemovalManagerView) == 0x89730c) ? 1 : -1];
typedef char AnimationManagerStandaloneOffset[(offsetof(AnimationVmRemovalManagerView, standalone) == 0x4bd180) ? 1 : -1];
