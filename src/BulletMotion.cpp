#include "BulletUpdate.hpp"
#include "AngleMath.hpp"
#include <math.h>

int __stdcall AdvanceStageTimer(StageTimerView *time);
#pragma intrinsic(atan2)

int __stdcall StepBulletDeceleration(BulletTransformView *bullet)
{
    if (bullet->decelerationTime.current > 16)
    {
        bullet->activeFlags ^= 1;
        return 1;
    }
    float excess = static_cast<float>(5.0 - bullet->decelerationTime.fraction * 5.0 * 0.0625);
    float magnitude = excess + bullet->speed;
    bullet->velocity.FromAngleMagnitude(bullet->angle, magnitude);
    AdvanceStageTimer(&bullet->decelerationTime);
    return 0;
}

static __forceinline int IntegrateBulletVector(BulletTransformView *bullet,
    StageTimerView *time, int duration, float magnitude,
    const BulletVectorView *acceleration, unsigned int flag)
{
    if (time->current >= duration)
    {
        bullet->activeFlags &= ~flag;
        return 1;
    }
    bullet->speed = magnitude * g_AnimationTimeScale + bullet->speed;
    BulletVectorView delta = {acceleration->x * g_AnimationTimeScale,
        acceleration->y * g_AnimationTimeScale, g_AnimationTimeScale * acceleration->z};
    bullet->velocity.x += delta.x;
    bullet->velocity.y += delta.y;
    bullet->velocity.z = delta.z + bullet->velocity.z;
    if (fabsf(bullet->velocity.x) > static_cast<double>(0.0001f) ||
        fabsf(bullet->velocity.y) > static_cast<double>(0.0001f))
        bullet->angle = static_cast<float>(atan2(bullet->velocity.y, bullet->velocity.x));
    AdvanceStageTimer(time);
    return 0;
}

int __stdcall StepBulletVectorAcceleration(BulletTransformView *bullet)
{
    return IntegrateBulletVector(bullet, &bullet->vectorTime, bullet->vectorDuration,
        bullet->vectorMagnitude, &bullet->vectorAcceleration, 4);
}

int __stdcall StepBulletSpeedChange(BulletTransformView *bullet)
{
    return IntegrateBulletVector(bullet, &bullet->changeTime, bullet->changeDuration,
        bullet->changeMagnitude, &bullet->changeVector, 0x20000000);
}

int __stdcall StepBulletPolarAcceleration(BulletTransformView *bullet)
{
    if (bullet->polarTime.current >= bullet->polarDuration)
    {
        bullet->activeFlags &= ~8u;
        return 1;
    }
    float angleDelta = bullet->angleDelta * g_AnimationTimeScale;
    bullet->angle = AddAngles(bullet->angle, angleDelta);
    float magnitude = bullet->speedDelta * g_AnimationTimeScale + bullet->speed;
    bullet->speed = magnitude;
    bullet->velocity.FromAngleMagnitude(bullet->angle, magnitude);
    AdvanceStageTimer(&bullet->polarTime);
    return 0;
}

static __forceinline void ResetBulletDirectionTime(StageTimerView *time)
{
    if (!(time->flags & 1))
    {
        time->fraction = 0.0f;
        time->current = 0;
        time->previous = -999999;
        time->scale = &g_AnimationTimeScale;
        time->flags |= 1;
    }
    time->fraction = 0.0f;
    time->current = 0;
    time->previous = -1;
}

static __forceinline int StepBulletDirection(BulletTransformView *bullet, unsigned int flag)
{
    float magnitude;
    if (bullet->directionTime.current >= bullet->directionInterval)
    {
        if (bullet->transformSound >= 0) g_BulletSoundPlayer.Play(bullet->transformSound);
        ++bullet->directionCompleted;
        if (flag == 0x10)
            bullet->angle = bullet->directionAngle + bullet->angle;
        else if (flag == 0x40)
            bullet->angle = bullet->directionAngle;
        else
        {
            float offset = bullet->directionAngle;
            bullet->angle = AddAngles(AimBulletAtPlayer(&bullet->position), offset);
        }
        magnitude = bullet->directionSpeed;
        bullet->speed = magnitude;
        ResetBulletDirectionTime(&bullet->directionTime);
        if (bullet->directionCompleted >= bullet->directionRepeat)
        {
            bullet->velocity.FromAngleMagnitude(bullet->angle, magnitude);
            bullet->activeFlags &= ~flag;
            return 1;
        }
    }
    else
        magnitude = bullet->speed - (bullet->directionTime.fraction * bullet->speed) /
            bullet->directionInterval;
    bullet->velocity.FromAngleMagnitude(bullet->angle, magnitude);
    AdvanceStageTimer(&bullet->directionTime);
    return 0;
}

int __stdcall StepBulletRelativeDirection(BulletTransformView *bullet)
{
    return StepBulletDirection(bullet, 0x10);
}
int __stdcall StepBulletAbsoluteDirection(BulletTransformView *bullet)
{
    return StepBulletDirection(bullet, 0x40);
}
int __stdcall StepBulletAimedDirection(BulletTransformView *bullet)
{
    return StepBulletDirection(bullet, 0x20);
}
