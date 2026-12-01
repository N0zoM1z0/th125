#include "AnimationVmRemoval.hpp"

static inline CreatedAnimationVmView *NodeVm(CreatedAnimationLinkView *node)
{
    return node->vm;
}

AnimationVmRemovalManagerView::~AnimationVmRemovalManagerView()
{
    for (CreatedAnimationLinkView *link = activeHead, *next; link; link = next)
    {
        next = link->next;
        RemoveVm(NodeVm(link));
    }
    for (CreatedAnimationLinkView *link = secondaryHead, *next; link; link = next)
    {
        next = link->next;
        RemoveVm(NodeVm(link));
    }
}
