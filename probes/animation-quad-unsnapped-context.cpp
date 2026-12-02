#include "AnimationQuadUnsnapped.hpp"
extern "C" void __stdcall UnsnappedAnimationProbe(AnimationManagerView *manager,
    CreatedAnimationVmView *vm)
{
    DrawUnsnappedAnimationVm(manager, vm);
}
