#include "StraightLaserDraw.hpp"
#include "AnimationVmDraw.hpp"

typedef int (LineLaserDrawView::*LineDrawSlot)();
typedef int (InfiniteLaserDrawView::*InfiniteDrawSlot)();
LineDrawSlot volatile g_LineDrawSlot = &LineLaserDrawView::Draw;
InfiniteDrawSlot volatile g_InfiniteDrawSlot = &InfiniteLaserDrawView::Draw;

extern "C" int __stdcall StraightLaserDrawProbe(LineLaserDrawView *line,
    InfiniteLaserDrawView *infinite, CreatedAnimationVmView *vm,
    AnimationManagerView *manager, int kind)
{
    if (kind == 0) return (line->*g_LineDrawSlot)();
    if (kind == 1) return (infinite->*g_InfiniteDrawSlot)();
    return RenderAnimationVm(vm, manager);
}
