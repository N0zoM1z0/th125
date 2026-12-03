#include "AnimationVmVisibility.hpp"

template<bool Visible>
static __forceinline void SetDrawFlag(AnimationVmView *vm)
{
    if (Visible)
        vm->flags |= 2u;
    else
        vm->flags &= ~2u;
}

template<bool Visible>
static __forceinline void SetVisibility(const AnimationVmId &id)
{
    AnimationVmView *vm = FindAnimationVm(g_AnimationManager, id);
    if (!vm) return;

    SetDrawFlag<Visible>(vm);
    if (!vm->childInterruptMode)
        for (AnimationVmLinkView *link = vm->children; link; link = link->next)
            SetDrawFlag<Visible>(link->vm);
}

void __stdcall ShowAnimationVm(const AnimationVmId &id)
{
    SetVisibility<true>(id);
}

void __stdcall HideAnimationVm(const AnimationVmId &id)
{
    SetVisibility<false>(id);
}
