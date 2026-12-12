#include "BulletUpdate.hpp"
#include <math.h>

// Compile-only context for bullet fades and music-room row placement.
// The music room uses the live origin rather than the bullet fade's zero start.
extern "C" void __stdcall BulletEffectTweenProbe(CreatedAnimationVmView *vm,
    const BulletVectorView *target, bool musicRoom, bool repositioning)
{
    AnimationVmView *view = reinterpret_cast<AnimationVmView *>(vm);
    if (!musicRoom)
    {
        SetBulletEffectTween(view, &g_BulletTweenZero, target, 30, 6);
    }
    else if (repositioning && !(fabsf(vm->origin.y - target->y) < 40.0f))
    {
        vm->origin.x = target->x;
        vm->origin.y = target->y;
        vm->origin.z = target->z;
    }
    else
    {
        SetBulletEffectTween(view, reinterpret_cast<const BulletVectorView *>(&vm->origin),
            target, 4, 0);
    }
}
