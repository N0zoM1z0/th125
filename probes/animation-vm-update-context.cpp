#include "AnimationVmRemoval.hpp"

extern "C" int __stdcall AnimationVmUpdateProbe(
    AnimationVmRemovalManagerView *manager, int secondary)
{
    return secondary ? manager->TickSecondary() : manager->TickActive();
}
