#include "AnimationVmRetire.hpp"
#include "AnimationVmActions.hpp"

void __stdcall RetireAnimationVmById(AnimationVmId id)
{
    MarkAnimationVmRetired(FindAnimationVm(g_AnimationManager, id));
}

void __stdcall RetireAnimationVm(int id)
{
    MarkAnimationVmRetired(g_AnimationManager->FindVm(id));
}
