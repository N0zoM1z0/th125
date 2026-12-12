#include "AnimationBatchRendering.hpp"

void ResetAnimationBatchBuffers();

extern "C" void __stdcall AnimationBatchResetProbe()
{
    reinterpret_cast<AnimationDrawBatchView *>(g_AnimationManager)->Flush();
    ResetAnimationBatchBuffers();
}
