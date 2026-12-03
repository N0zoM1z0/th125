#include "AnimationRuntime.hpp"
#include "BulletTransform.hpp"

void __stdcall InterruptBulletAnimation(CreatedAnimationVmView *bulletVm)
{
    AnimationVmView *vm = reinterpret_cast<AnimationVmView *>(bulletVm);
    AnimationInterruptCallback callback = vm->interruptCallback;
    if (callback) callback(vm, 2);
    vm->pendingInterrupt = 2;
}
