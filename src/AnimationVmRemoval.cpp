#include "AnimationVmRemoval.hpp"

static __forceinline void UnlinkAnimationNode(CreatedAnimationLinkView *node)
{
    if (node->next) node->next->previous = node->previous;
    if (node->previous) node->previous->next = node->next;
    node->next = 0;
    node->previous = 0;
}

int AnimationVmRemovalManagerView::RemoveVm(CreatedAnimationVmView *vm)
{
    CreatedAnimationLinkView *node = &vm->link;
    if (node == activeTail) activeTail = vm->link.previous;
    if (node == activeHead) activeHead = vm->link.next;
    if (node == secondaryTail) secondaryTail = vm->link.previous;
    if (node == secondaryHead) secondaryHead = vm->link.next;
    if (vm->removalCallback) vm->removalCallback(vm);
    UnlinkAnimationNode(node);
    if (!vm->childLink.previous)
        for (CreatedAnimationLinkView *child = vm->childLink.next; child; child = child->next)
        {
            child->vm->parent = 0;
            child->vm->flags |= 0x20000000;
        }
    UnlinkAnimationNode(&vm->childLink);
    if (vm >= slots && vm < slots + 4096)
    {
        occupied[vm - slots] = 0;
        vm->~CreatedAnimationVmView();
    }
    else delete vm;
    return 0;
}
