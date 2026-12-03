#include "AnimationVmPlacement.hpp"

AnimationVmView *__stdcall ResolveAnimationVmId(AnimationVmId &id)
{
    AnimationVmView *vm = FindAnimationVm(g_AnimationManager, id);
    if (!vm)
        id.value = 0;
    return vm;
}

void __stdcall SetAnimationVmPositionById(AnimationVmId id, const CameraVector &position)
{
    AnimationVmView *vm = FindAnimationVm(g_AnimationManager, id);
    if (vm)
        reinterpret_cast<CreatedAnimationVmView *>(vm)->position = position;
}

void __stdcall SetAnimationVmPositionFromHandle(const AnimationVmId &id, const CameraVector &position)
{
    AnimationVmId selected(id.value);
    AnimationVmView *vm = FindAnimationVm(g_AnimationManager, selected);
    if (vm)
        reinterpret_cast<CreatedAnimationVmView *>(vm)->position = position;
}
