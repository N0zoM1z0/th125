#include "AnimationVmActions.hpp"

static inline void ApplyAnimationInterrupt(AnimationVmView *vm, short interrupt)
{
    if (vm->interruptCallback) vm->interruptCallback(vm, interrupt);
    vm->pendingInterrupt = interrupt;
}

void __stdcall SetAnimationInterruptById(AnimationVmId id, short interrupt)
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

void __stdcall RunAnimationInterruptById(AnimationVmId id, short interrupt)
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

// Keep the raw-ID entry points for callers that still use AnimationRuntime.hpp.
void __stdcall SetAnimationInterrupt(int id, short interrupt)
{
    SetAnimationInterruptById(id, interrupt);
}

void __stdcall RunAnimationInterrupt(int id, short interrupt)
{
    RunAnimationInterruptById(id, interrupt);
}
