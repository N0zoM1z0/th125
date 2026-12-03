#include "AnimationVmLookup.hpp"

static inline void ApplyAnimationInterrupt(AnimationVmView *vm, short interrupt)
{
    if (vm->interruptCallback) vm->interruptCallback(vm, interrupt);
    vm->pendingInterrupt = interrupt;
}

void __stdcall SetAnimationInterrupt(int id, short interrupt)
{
    AnimationVmView *vm = FindAnimationVm(g_AnimationManager, id);
    if (vm)
    {
        ApplyAnimationInterrupt(vm, interrupt);
        if (vm->childInterruptMode == 0)
            for (AnimationVmLinkView *link = vm->children; link; link = link->next)
                ApplyAnimationInterrupt(link->vm, interrupt);
    }
}

void __stdcall RunAnimationInterrupt(int id, short interrupt)
{
    AnimationVmView *vm = FindAnimationVm(g_AnimationManager, id);
    if (vm)
    {
        ApplyAnimationInterrupt(vm, interrupt);
        vm->Advance();
        if (vm->childInterruptMode == 0)
            for (AnimationVmLinkView *link = vm->children; link; link = link->next)
            {
                ApplyAnimationInterrupt(link->vm, interrupt);
                link->vm->Advance();
            }
    }
}
