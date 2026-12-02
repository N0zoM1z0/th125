#include "AnimationVmMode7.hpp"
extern "C" int __stdcall AnimationVmMode7Probe(AnimationManagerView *manager,CreatedAnimationVmView *vm,int draw)
{
    if (draw) return DrawAnimationMode7(manager,vm);
    return BuildAnimationWorldMatrix(manager,vm);
}
