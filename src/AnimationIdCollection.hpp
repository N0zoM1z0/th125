#pragma once
#include "AnimationCreation.hpp"

// Prefix used by the 0x4032B0 release path; complete nominal type is open.
struct AnimationIdCollectionView
{
    int count;
    unsigned int unknown004;
    AnimationVmId *ids;
    void *buffer0c, *buffer10, *buffer14;
};

void __stdcall ReleaseAnimationIdCollection(AnimationIdCollectionView *collection);
