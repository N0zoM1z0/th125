#pragma once
#include "AnimationCreation.hpp"

struct AnimationManagerBindingView
{
    int id;
    unsigned char unknown004[0x24];
};

struct AnimationManagerDrawCacheView
{
    int unknown000, mode, value;
    unsigned char states[5], unknown011[7];
    int index;
};

// Physical manager fields used by VM lifecycle; intervening storage is opaque.
struct AnimationVmRemovalManagerView
{
    AnimationManagerBindingView bindings[4];
    unsigned char unknown0a0[0x10];
    float drawOffsetX, drawOffsetY; // cleared before layer 20
    int updateCount;
    CreatedAnimationVmView slots[4096];
    unsigned char occupied[4096];
    int cursor;
    unsigned char unknown4bd0c0[0x4bd180 - 0x4bd0c0];
    CreatedAnimationVmView standalone;
    AnimationManagerDrawCacheView drawCache;
    unsigned char unknown4bd658[0x88d6c0 - 0x4bd658];
    CreatedAnimationLinkView *activeHead, *activeTail;
    CreatedAnimationLinkView *secondaryHead, *secondaryTail;
    CreatedAnimationVmView layers[33];
    unsigned int nextId, unknown897310[2];

    AnimationVmRemovalManagerView();
    ~AnimationVmRemovalManagerView();
    int RemoveVm(CreatedAnimationVmView *vm);
    int UpdateActive();
    int UpdateSecondary();
};

typedef char AnimationRemovalOccupiedOffset[(offsetof(AnimationVmRemovalManagerView, occupied) == 0x4bc0bc) ? 1 : -1];
typedef char AnimationRemovalActiveOffset[(offsetof(AnimationVmRemovalManagerView, activeHead) == 0x88d6c0) ? 1 : -1];
typedef char AnimationManagerLayersOffset[(offsetof(AnimationVmRemovalManagerView, layers) == 0x88d6d0) ? 1 : -1];
typedef char AnimationManagerUpdateCountOffset[(offsetof(AnimationVmRemovalManagerView, updateCount) == 0xb8) ? 1 : -1];
typedef char AnimationManagerSize[(sizeof(AnimationVmRemovalManagerView) == 0x897318) ? 1 : -1];
typedef char AnimationManagerStandaloneOffset[(offsetof(AnimationVmRemovalManagerView, standalone) == 0x4bd180) ? 1 : -1];
typedef char AnimationManagerCacheOffset[(offsetof(AnimationVmRemovalManagerView, drawCache) == 0x4bd63c) ? 1 : -1];
typedef char AnimationManagerNextIdOffset[(offsetof(AnimationVmRemovalManagerView, nextId) == 0x89730c) ? 1 : -1];
