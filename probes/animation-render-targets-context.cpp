#include "AnimationRenderTargets.hpp"

// Dynamic operation selects actual resource owners; this anchor PE is not run.
extern "C" void __stdcall AnimationRenderTargetsProbe(int operation)
{
    if(operation==0)ReleaseAnimationRenderTargets();
    else RecreateAnimationRenderTargets();
}
