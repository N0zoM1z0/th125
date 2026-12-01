#pragma once
#include "AnimationRuntime.hpp"

static inline void MarkAnimationVmRetired(AnimationVmView *vm)
{
    if (!vm) return;
    vm->flags |= 0x20000000;
    if (!vm->childInterruptMode)
        for (AnimationVmLinkView *link = vm->children; link; link = link->next)
            link->vm->flags |= 0x20000000;
}

void __stdcall RetireAnimationVm(int id);
