#include "AnimationVmRemoval.hpp"
#include "MainRuntime.hpp"

int AnimationVmRemovalManagerView::UpdateActive()
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    CreatedAnimationVmView *tails[31];
    for (int i = 0; i < 31; ++i)
    {
        tails[i] = &layers[i];
        tails[i]->renderNext = 0;
    }
    for (CreatedAnimationLinkView *link = activeHead, *next; link; link = next)
    {
        CreatedAnimationVmView *vm = link->vm;
        next = link->next;
        if (vm->flags & 0x20000000) RemoveVm(vm);
        else if (vm->updateCallback && vm->updateCallback(vm)) RemoveVm(vm);
        else if (vm->Advance()) RemoveVm(vm);
        else
        {
            tails[vm->layer]->renderNext = vm;
            tails[vm->layer] = vm;
            vm->renderNext = 0;
        }
        ++updateCount;
    }
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    return 1;
}

int AnimationVmRemovalManagerView::UpdateSecondary()
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    CreatedAnimationVmView *tails[2];
    layers[31].renderNext = 0;
    layers[32].renderNext = 0;
    tails[0] = &layers[31];
    tails[1] = &layers[32];
    updateCount = 0;
    for (CreatedAnimationLinkView *link = secondaryHead, *next; link; link = next)
    {
        CreatedAnimationVmView *vm = link->vm;
        next = link->next;
        if (vm->flags & 0x20000000) RemoveVm(vm);
        else
        {
            if (vm->updateCallback) vm->updateCallback(vm);
            if (vm->Advance()) RemoveVm(vm);
            else
            {
                if (vm->layer != 31 && vm->layer != 32) vm->layer = 31;
                tails[vm->layer - 31]->renderNext = vm;
                tails[vm->layer - 31] = vm;
                vm->renderNext = 0;
            }
        }
        ++updateCount;
    }
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    return 1;
}
