#include "BulletUpdate.hpp"
#include "StageTween.hpp"

// Normalize the time first; the easing input is rounded before dispatch.
float __stdcall BulletScaleTweenFactor(BulletScalarTween *tween)
{
    float progress = tween->time.fraction / tween->duration;
    const unsigned int curve = static_cast<unsigned int>(tween->mode) - 1;
    return curve <= 15 ? EvaluateStageEasing(curve, progress) : progress;
}

static __forceinline void FinishTweenTime(StageTimerView &time, int frame)
{
    if (!(time.flags & 1))
    {
        time.fraction = 0.0f;
        time.current = 0;
        time.previous = -999999;
        time.scale = &g_AnimationTimeScale;
        time.flags |= 1;
    }
    time.current = frame;
    time.previous = frame - 1;
    time.fraction = static_cast<float>(frame);
}

float __stdcall StepBulletScale(BulletScalarTween *tween)
{
    int duration = tween->duration;
    if (duration > 0)
    {
        AdvanceStageTimer(&tween->time);
        duration = tween->duration;
        if (tween->time.current >= duration)
        {
            const int end = tween->duration;
            FinishTweenTime(tween->time, end);
            tween->duration = 0;
            if (tween->mode != 7) return tween->target;
            return tween->initial;
        }
    }
    if (tween->mode == 7)
    {
        const float next = tween->target + tween->initial;
        tween->initial = next;
        return next;
    }
    if (tween->mode == 17)
    {
        tween->initial = tween->control2 + tween->initial;
        tween->control2 = tween->target + tween->control2;
        return tween->initial;
    }
    if (tween->mode == 8)
    {
        float progress = tween->time.fraction / duration;
        // Keep the four basis weights at float precision, not the products.
        const double twice = progress + progress;
        const double complement = 1.0 - progress;
        const double shifted = progress - 1.0;
        const float b = static_cast<float>((progress * progress) * (3.0 - twice));
        const float a = static_cast<float>((shifted * shifted) * (1.0 + twice));
        const float c = static_cast<float>((complement * complement) * progress);
        const float d = static_cast<float>(progress * (shifted * progress));
        return (b * tween->target + a * tween->initial) + c * tween->control1 + d * tween->control2;
    }
    const float progress = BulletScaleTweenFactor(tween);
    return progress * (tween->target - tween->initial) + tween->initial;
}
