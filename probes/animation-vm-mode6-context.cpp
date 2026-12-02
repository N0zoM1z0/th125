#include "AnimationVmMode6.hpp"
extern "C" int __stdcall AnimationVmMode6Probe(AnimationManagerView *manager,CreatedAnimationVmView *vm)
{
    return DrawAnimationMode6(manager,vm);
}
