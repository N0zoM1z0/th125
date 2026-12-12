#include "AnimationBackBufferCopy.hpp"

extern "C" void __stdcall AnimationBackBufferCopyProbe(AnimationDrawBatchView *renderer,
    const AnimationBackBufferCopyRequest *request)
{
    CopyBackBufferToAnimationTexture(renderer, request);
    FlushAnimationBackBufferCopies();
}
