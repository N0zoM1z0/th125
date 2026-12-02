#include "AnimationQuadDraw.hpp"
extern "C" int __stdcall AnimationQuadDrawProbe(AnimationManagerView *manager,
    CreatedAnimationVmView *vm, int mode)
{
    return DrawDebugTextVm(manager, vm, mode);
}
