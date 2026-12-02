#include "AnimationQuadRotation.hpp"
extern "C" void __stdcall RotatedAnimationProbe(AnimationManagerView *manager,
    CreatedAnimationVmView *vm)
{
    DrawRotatedAnimationVm(manager, vm);
}
