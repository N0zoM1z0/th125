#include "AnimationVmRemoval.hpp"

extern "C" void __stdcall AnimationManagerDestroyProbe(
    AnimationVmRemovalManagerView *manager)
{
    manager->~AnimationVmRemovalManagerView();
}
