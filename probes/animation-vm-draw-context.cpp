#include "AnimationVmDraw.hpp"
extern "C" int __stdcall AnimationVmDrawProbe(CreatedAnimationVmView *vm,AnimationManagerView *manager)
{
    return RenderAnimationVm(vm,manager);
}
