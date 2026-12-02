#include "AnimationVmMode8.hpp"
extern "C" int __stdcall AnimationVmMode8Probe(AnimationManagerView *manager,CreatedAnimationVmView *vm)
{
    return DrawAnimationMode8(manager,vm);
}
