#include "AnimationVmRetire.hpp"

void __stdcall RetireAnimationVm(int id)
{
    MarkAnimationVmRetired(g_AnimationManager->FindVm(id));
}
