#include "BulletUpdate.hpp"

void __stdcall SetBulletEffectTween(AnimationVmView *vm, const BulletVectorView *initial,
    const BulletVectorView *target, int duration, unsigned char mode)
{
    CreatedAnimationVmView *created = reinterpret_cast<CreatedAnimationVmView *>(vm);
    BulletVectorTween &tween = reinterpret_cast<BulletVectorTween &>(created->tween0);
    tween.duration = duration;
    tween.control1 = g_BulletTweenZero;
    tween.control2 = g_BulletTweenZero;
    tween.mode = mode;
    tween.initial = *initial;
    tween.target = *target;
    if (!(tween.time.flags & 1))
    {
        tween.time.fraction = 0.0f;
        tween.time.current = 0;
        tween.time.previous = -999999;
        tween.time.scale = &g_AnimationTimeScale;
        tween.time.flags |= 1;
    }
    tween.time.fraction = 0.0f;
    tween.time.current = 0;
    tween.time.previous = -1;
}
