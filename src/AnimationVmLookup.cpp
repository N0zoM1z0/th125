#include "AnimationVmLookup.hpp"

static __forceinline AnimationVmView *FindVmInLists(AnimationManagerView *manager, int id)
{
    if (!id) return 0;
    for (AnimationVmLinkView *link = manager->active; link; link = link->next)
        if (link->vm->id == id) return link->vm;
    for (AnimationVmLinkView *link = manager->secondary; link; link = link->next)
        if (link->vm->id == id) return link->vm;
    return 0;
}

AnimationVmView *__stdcall FindAnimationVm(AnimationManagerView *manager, AnimationVmId id)
{
    return FindVmInLists(manager, static_cast<int>(id.value));
}

// Existing composed probes still use their raw-ID member declaration.
AnimationVmView *AnimationManagerView::FindVm(int id)
{
    return FindVmInLists(this, id);
}
