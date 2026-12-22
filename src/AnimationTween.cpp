#include "AnimationScriptExecute.hpp"
#include "StageTimerAdd.hpp"
#include <math.h>

inline AnimationColorValue AnimationColorValue::operator+(const AnimationColorValue &other) const
{
    return AnimationColorValue(r + other.r, g + other.g, b + other.b);
}

inline AnimationColorValue AnimationColorValue::operator-(const AnimationColorValue &other) const
{
    return AnimationColorValue(r - other.r, g - other.g, b - other.b);
}

inline AnimationColorValue AnimationColorValue::operator*(float scale) const
{
    return AnimationColorValue(static_cast<int>(r * scale), static_cast<int>(g * scale),
        static_cast<int>(b * scale));
}

inline AnimationFloatPair AnimationFloatPair::operator+(const AnimationFloatPair &other) const
{
    return AnimationFloatPair(x + other.x, y + other.y);
}

inline AnimationFloatPair AnimationFloatPair::operator-(const AnimationFloatPair &other) const
{
    return AnimationFloatPair(x - other.x, y - other.y);
}

inline AnimationFloatPair AnimationFloatPair::operator*(float scale) const
{
    return AnimationFloatPair(x * scale, y * scale);
}

namespace
{
__forceinline void ResetTweenTime(StageTimerView &time)
{
    if (!(time.flags & 1))
    {
        time.fraction = 0.0f;
        time.current = 0;
        time.previous = -999999;
        time.scale = &g_AnimationTimeScale;
        time.flags |= 1;
    }
    time.current = 0;
    time.previous = -1;
    time.fraction = 0.0f;
}

template<class Value> __forceinline float TweenFactor(const AnimationTween<Value> *self)
{
    float progress = self->time.fraction / self->duration;
    unsigned int curve = static_cast<unsigned int>(self->mode) - 1;
    return curve <= 15 ? EvaluateStageEasing(curve, progress) : progress;
}

template<class Value> __forceinline void SetTweenRange(AnimationTween<Value> &tween,
    const Value &initial, const Value &target)
{
    tween.initial = initial;
    tween.target = target;
}

__forceinline void HermiteWeights(float progress, float &a, float &b, float &c, float &d)
{
    a = static_cast<float>((2.0 * progress + 1.0) * ((progress - 1.0) * (progress - 1.0)));
    b = static_cast<float>((3.0 - 2.0 * progress) * (progress * progress));
    c = static_cast<float>((1.0 - progress) * (1.0 - progress) * progress);
    d = static_cast<float>((progress - 1.0) * progress * progress);
}
}

AnimationColorValue __stdcall StepAnimationColorTween(AnimationTween<AnimationColorValue> *self)
{
    if (self->duration > 0)
    {
        AdvanceStageTimer(&self->time);
        if (self->time.current >= self->duration)
        {
            SetStageTimer(&self->time, self->duration);
            self->duration = 0;
            if (self->mode != 7)
                return self->target;
            return self->initial;
        }
    }
    if (self->mode == 7)
    {
        self->initial = self->target + self->initial;
        return self->initial;
    }
    if (self->mode == 17)
    {
        self->initial = self->control2 + self->initial;
        self->control2 = self->control2 + self->target;
        return self->initial;
    }
    if (self->mode == 8)
    {
        float progress = self->time.fraction / self->duration;
        float a, b, c, d;
        HermiteWeights(progress, a, b, c, d);
        return ((self->initial * a + self->target * b) + self->control1 * c) + self->control2 * d;
    }
    float factor = TweenFactor(self);
    return (self->target - self->initial) * factor + self->initial;
}

int __stdcall StepAnimationAlphaTween(AnimationTween<int> *self)
{
    if (self->duration > 0)
    {
        AdvanceStageTimer(&self->time);
        if (self->time.current >= self->duration)
        {
            SetStageTimer(&self->time, self->duration);
            self->duration = 0;
            if (self->mode != 7)
                return self->target;
            return self->initial;
        }
    }
    if (self->mode == 7)
    {
        self->initial += self->target;
        return self->initial;
    }
    if (self->mode == 17)
    {
        self->initial += self->control2;
        self->control2 += self->target;
        return self->initial;
    }
    if (self->mode == 8)
    {
        float progress = self->time.fraction / self->duration;
        float a, b, c, d;
        HermiteWeights(progress, a, b, c, d);
        return static_cast<int>(self->initial * a + self->target * b + self->control1 * c
            + self->control2 * d);
    }
    float factor = TweenFactor(self);
    return static_cast<int>((self->target - self->initial) * factor + self->initial);
}

AnimationFloatPair __stdcall StepAnimationScaleTween(AnimationTween<AnimationFloatPair> *self)
{
    if (self->duration > 0)
    {
        AdvanceStageTimer(&self->time);
        if (self->time.current >= self->duration)
        {
            SetStageTimer(&self->time, self->duration);
            self->duration = 0;
            if (self->mode != 7)
                return self->target;
            return self->initial;
        }
    }
    if (self->mode == 7)
    {
        self->initial = self->target + self->initial;
        return self->initial;
    }
    if (self->mode == 17)
    {
        self->initial = self->control2 + self->initial;
        self->control2 = self->control2 + self->target;
        return self->initial;
    }
    if (self->mode == 8)
    {
        float progress = self->time.fraction / self->duration;
        float a, b, c, d;
        HermiteWeights(progress, a, b, c, d);
        return ((self->initial * a + self->target * b) + self->control1 * c) + self->control2 * d;
    }
    float factor = TweenFactor(self);
    return (self->target - self->initial) * factor + self->initial;
}

void __stdcall StartAnimationAlphaTween(AnimationScriptVm *vm, int duration, unsigned char mode,
    unsigned char initial, unsigned char target)
{
    AnimationTween<int> &tween = vm->alphaTween;
    tween.duration = duration;
    tween.mode = mode;
    tween.initial = initial;
    tween.control1 = 0;
    tween.control2 = 0;
    tween.target = target;
    ResetTweenTime(tween.time);
}

void __stdcall StartAnimationColorTween(AnimationScriptVm *vm, int duration, unsigned char mode,
    const AnimationColorBytes *initial, const AnimationColorBytes *target)
{
    AnimationTween<AnimationColorValue> &tween = vm->colorTween;
    const unsigned char *from = reinterpret_cast<const unsigned char *>(initial);
    const unsigned char *to = reinterpret_cast<const unsigned char *>(target);
    tween.duration = duration;
    const AnimationColorValue zero(0, 0, 0);
    tween.control1 = zero;
    tween.control2 = zero;
    tween.mode = mode;
    SetTweenRange(tween, AnimationColorValue(from[0], from[1], from[2]),
        AnimationColorValue(to[0], to[1], to[2]));
    ResetTweenTime(tween.time);
}

void __stdcall StartAnimationColor2Tween(AnimationScriptVm *vm, int duration, unsigned char mode,
    const AnimationColorBytes *initial, const AnimationColorBytes *target)
{
    AnimationTween<AnimationColorValue> &tween = vm->color2Tween;
    const unsigned char *from = reinterpret_cast<const unsigned char *>(initial);
    const unsigned char *to = reinterpret_cast<const unsigned char *>(target);
    tween.duration = duration;
    const AnimationColorValue zero(0, 0, 0);
    tween.control1 = zero;
    tween.control2 = zero;
    tween.mode = mode;
    SetTweenRange(tween, AnimationColorValue(from[0], from[1], from[2]),
        AnimationColorValue(to[0], to[1], to[2]));
    ResetTweenTime(tween.time);
}

void __stdcall StartAnimationAlpha2Tween(AnimationScriptVm *vm, int duration, unsigned char mode,
    unsigned char initial, unsigned char target)
{
    AnimationTween<int> &tween = vm->alpha2Tween;
    tween.mode = mode;
    tween.duration = duration;
    tween.target = target;
    tween.initial = initial;
    ResetTweenTime(tween.time);
}

void __stdcall StartAnimationScaleTween(AnimationScriptVm *vm, int duration, unsigned char mode,
    const AnimationFloatPair *initial, const AnimationFloatPair *target)
{
    AnimationTween<AnimationFloatPair> &tween = vm->scaleTween;
    tween.duration = duration;
    tween.mode = mode;
    tween.initial = *initial;
    tween.target = *target;
    ResetTweenTime(tween.time);
}

void __stdcall StartAnimationScale2Tween(AnimationScriptVm *vm, int duration, unsigned char mode,
    const AnimationFloatPair *initial, const AnimationFloatPair *target)
{
    AnimationTween<AnimationFloatPair> &tween = vm->scale2Tween;
    tween.duration = duration;
    tween.mode = mode;
    tween.initial = *initial;
    tween.target = *target;
    ResetTweenTime(tween.time);
}

void __stdcall ResetStageVectorTweenTime(StageVectorTween *self)
{
    ResetTweenTime(self->time);
}

void __stdcall ResetStageScalarTweenTime(AnimationTween<float> *self)
{
    ResetTweenTime(self->time);
}

void __stdcall CopyStageTimer(StageTimerView *self, StageTimerView source)
{
    SetStageTimer(self, source.current);
}

void __stdcall SubtractStageTimer(StageTimerView *self, int frames)
{
    AddStageTimer(self, static_cast<float>(-frames));
}

__declspec(noinline) float __stdcall AnimationSine(float angle)
{
    return sinf(angle);
}

__declspec(noinline) float __stdcall AnimationCosine(float angle)
{
    return cosf(angle);
}

__declspec(noinline) float __stdcall AnimationTangent(float angle)
{
    return tanf(angle);
}
