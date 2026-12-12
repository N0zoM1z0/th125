#pragma once
#include "AnimationBatchRendering.hpp"

struct AnimationBackBufferCopyRequest
{
    int documentIndex, textureIndex;
    int sourceX, sourceY, sourceWidth, sourceHeight;
    int destinationX, destinationY, destinationWidth, destinationHeight;
};
typedef char BackBufferRequestSize[(sizeof(AnimationBackBufferCopyRequest) == 0x28) ? 1 : -1];

void __stdcall CopyBackBufferToAnimationTexture(AnimationDrawBatchView *renderer,
    const AnimationBackBufferCopyRequest *request);
void FlushAnimationBackBufferCopies();
