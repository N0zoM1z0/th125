#include "AnimationRuntime.hpp"

AnimationVmView *AnimationManagerView::FindVm(int id)
{
    if (!id) return 0;
    for (AnimationVmLinkView *link = active; link; link = link->next)
        if (link->vm->id == id) return link->vm;
    for (AnimationVmLinkView *link = secondary; link; link = link->next)
        if (link->vm->id == id) return link->vm;
    return 0;
}
