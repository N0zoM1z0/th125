// Draws are entered through the real render dispatcher.
#include "AnimationVmDraw.hpp"

extern "C" int __stdcall AnimationShapeProbe(CreatedAnimationVmView *vm,
    AnimationManagerView *manager)
{
    return RenderAnimationVm(vm, manager);
}
