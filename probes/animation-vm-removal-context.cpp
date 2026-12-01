#include "AnimationVmRemoval.hpp"

extern "C" int __stdcall AnimationVmRemovalProbe(
    AnimationVmRemovalManagerView *manager, CreatedAnimationVmView *vm)
{
    return manager->RemoveVm(vm);
}
