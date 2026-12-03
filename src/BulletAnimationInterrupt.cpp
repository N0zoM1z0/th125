#include "AnimationRuntime.hpp"
#include "BulletUpdate.hpp"

void __stdcall InterruptBulletAnimation(CreatedAnimationVmView *bulletVm)
{
    AnimationVmView *vm = reinterpret_cast<AnimationVmView *>(bulletVm);
    AnimationInterruptCallback callback = vm->interruptCallback;
    if (callback) callback(vm, 2);
    vm->pendingInterrupt = 2;
}

void __stdcall SignalBulletAnimation(CreatedAnimationVmView *bulletVm, short interrupt)
{
    AnimationVmView *vm = reinterpret_cast<AnimationVmView *>(bulletVm);
    AnimationInterruptCallback callback = vm->interruptCallback;
    if (callback) callback(vm, interrupt);
    vm->pendingInterrupt = interrupt;
}
