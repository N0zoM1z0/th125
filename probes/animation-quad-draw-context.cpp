#include "AnimationQuadDraw.hpp"
extern "C" int __stdcall AnimationQuadDrawProbe(AnimationManagerView *manager,
    CreatedAnimationVmView *vm, unsigned char mode)
{
    return DrawDebugTextVm(manager, vm, mode);
}
