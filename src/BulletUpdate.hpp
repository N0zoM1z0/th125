#pragma once
#include "BulletTransform.hpp"
#include "AnimationRuntime.hpp"
#include "AnimationCreation.hpp"
#include "TextSurface.hpp"

struct BulletCollisionSize { float width, height; };
int __stdcall UpdateBullet(BulletTransformView *bullet);
void __stdcall RemoveBullet(BulletTransformView *bullet);
float __stdcall StepBulletScale(BulletScalarTween *tween);
void __stdcall SignalBulletAnimation(CreatedAnimationVmView *vm, short interrupt);
int __stdcall ExecuteBulletAnimation(CreatedAnimationVmView *vm);
int __stdcall CheckBulletRectangle(const BulletVectorView *position,
    const BulletCollisionSize *size);
int __stdcall CheckBulletCircle(const BulletVectorView *position, float radius);
int __stdcall IsBulletOutside(const BulletVectorView *position, float width, float height);
int __stdcall IsBulletOutsideMargin(const BulletVectorView *position, float x, float y);
float __stdcall NextBulletRandomFloat(TextRandomStateView *state);
float NextBulletRandomAngle();
void __stdcall SpawnBulletReward(const BulletVectorView *position, int color);
AnimationVmView *__stdcall ResolveBulletEffect(AnimationVmId *id);
void __stdcall SetBulletEffectTween(AnimationVmView *vm, const BulletVectorView *target,
    const BulletVectorView *initial, int duration, unsigned char mode);

int __stdcall StepBulletDeceleration(BulletTransformView *bullet);
int __stdcall StepBulletVectorAcceleration(BulletTransformView *bullet);
int __stdcall StepBulletSpeedChange(BulletTransformView *bullet);
int __stdcall StepBulletPolarAcceleration(BulletTransformView *bullet);
int __stdcall StepBulletRelativeDirection(BulletTransformView *bullet);
int __stdcall StepBulletAbsoluteDirection(BulletTransformView *bullet);
int __stdcall StepBulletAimedDirection(BulletTransformView *bullet);
int __stdcall StepBulletBounce(BulletTransformView *bullet);
int __stdcall StepBulletPositionTween(BulletTransformView *bullet);
int __stdcall StepBulletAngleSpeed(BulletTransformView *bullet);
int __stdcall StepBulletSpecial(BulletTransformView *bullet);
void __stdcall StepBulletWrap0(BulletTransformView *bullet);
void __stdcall StepBulletWrap1(BulletTransformView *bullet);
