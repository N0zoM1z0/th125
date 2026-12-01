#include "AnimationIdCollection.hpp"
#include "AnimationRuntime.hpp"
#include <stdlib.h>

static __forceinline AnimationVmView *FindCollectionVm(unsigned int id)
{
    if (!id) return 0;
    for (AnimationVmLinkView *link = g_AnimationManager->active; link; link = link->next)
        if (static_cast<unsigned int>(link->vm->id) == id) return link->vm;
    for (AnimationVmLinkView *link = g_AnimationManager->secondary; link; link = link->next)
        if (static_cast<unsigned int>(link->vm->id) == id) return link->vm;
    return 0;
}

static __forceinline void RetireCollectionVm(unsigned int id)
{
    AnimationVmView *vm = FindCollectionVm(id);
    if (!vm) return;
    vm->flags |= 0x20000000;
    if (!vm->childInterruptMode)
        for (AnimationVmLinkView *link = vm->children; link; link = link->next)
            link->vm->flags |= 0x20000000;
}

void __stdcall ReleaseAnimationIdCollection(AnimationIdCollectionView *collection)
{
    if (collection->buffer10)
    {
        free(collection->buffer10);
        collection->buffer10 = 0;
    }
    if (collection->buffer14)
    {
        free(collection->buffer14);
        collection->buffer14 = 0;
    }
    for (int i = 0; i < collection->count - 1; ++i)
    {
        AnimationVmId *slot = &collection->ids[i];
        RetireCollectionVm(slot->value);
        *slot = AnimationVmId(0);
    }
    if (collection->ids)
    {
        free(collection->ids);
        collection->ids = 0;
    }
    if (collection->buffer0c)
    {
        free(collection->buffer0c);
        collection->buffer0c = 0;
    }
}
