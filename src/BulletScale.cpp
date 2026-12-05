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
    if (tween->duration > 0)
    {
        AdvanceStageTimer(&tween->time);
        if (tween->time.current >= tween->duration)
        {
            FinishTweenTime(tween->time, tween->duration);
            tween->duration = 0;
            if (tween->mode != 7) return tween->target;
            return tween->initial;
        }
    }
    if (tween->mode == 7)
        return tween->initial = static_cast<float>(tween->initial + tween->target);
    if (tween->mode == 17)
    {
        tween->initial += tween->control2;
        tween->control2 += tween->target;
        return tween->initial;
    }
    if (tween->mode == 8)
    {
        // Hermite basis weights are rounded to float before scaling the values.
        float t = tween->time.fraction / tween->duration;
        return static_cast<float>(
            static_cast<float>((t - 1.0) * (t - 1.0) * (2.0 * t + 1.0)) * tween->initial +
            static_cast<float>(t * t * (3.0 - 2.0 * t)) * tween->target +
            static_cast<float>((1.0 - t) * (1.0 - t) * t) * tween->control1 +
            static_cast<float>((t - 1.0) * t * t) * tween->control2);
    }
    float factor = BulletScaleTweenFactor(tween);
    return static_cast<float>((tween->target - tween->initial) * factor + tween->initial);
}
