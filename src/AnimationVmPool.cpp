#include "AnimationCreation.hpp"
#include "AnimationRuntime.hpp"

struct AnimationVmPoolView
{
    unsigned char unknown000[0xbc];
    CreatedAnimationVmView slots[4096];
    unsigned char occupied[4096];
    int cursor;
};

typedef char AnimationVmPoolFlagsOffset[(offsetof(AnimationVmPoolView, occupied) == 0x4bc0bc) ? 1 : -1];
typedef char AnimationVmPoolCursorOffset[(offsetof(AnimationVmPoolView, cursor) == 0x4bd0bc) ? 1 : -1];

CreatedAnimationVmView *AllocateAnimationVm()
{
    AnimationVmPoolView *pool = reinterpret_cast<AnimationVmPoolView *>(g_AnimationManager);
    int index = pool->cursor;
    CreatedAnimationVmView *vm = &pool->slots[index];
    if (!pool->occupied[index]) pool->occupied[index] = 1;
    else
    {
        pool->cursor = (pool->cursor + 1) % 4096;
        vm = &pool->slots[pool->cursor];
        if (!pool->occupied[pool->cursor])
        {
            ResetCreatedAnimationVm(vm);
            pool->occupied[pool->cursor] = 1;
        }
        else
        {
            vm = new CreatedAnimationVmView;
            ResetCreatedAnimationVm(vm);
        }
    }
    pool->cursor = (pool->cursor + 1) % 4096;
    return vm;
}
