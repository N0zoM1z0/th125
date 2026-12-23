#include "BulletMotionExtra.hpp"
#include "StageTween.hpp"
#include "StageTimerAdd.hpp"
#include "AngleMath.hpp"
#include <math.h>
#pragma intrinsic(atan2)

int __stdcall ReflectBulletLeft(BulletTransformView *bullet)
{
    if (bullet->position.x < -192.0f)
    {
        if (!(bullet->bounceFlags & 0x10))
        {
            float reflected = static_cast<float>(-bullet->angle - static_cast<double>(3.1415927f));
            bullet->angle = AddAngles(reflected, 0.0f);
            bullet->position.x = static_cast<float>(-384.0 - bullet->position.x);
        }
        return 1;
    }
    return 0;
}
int __stdcall ReflectBulletRight(BulletTransformView *bullet)
{
    if (bullet->position.x >= 192.0f)
    {
        if (!(bullet->bounceFlags & 0x10))
        {
            float reflected = static_cast<float>(-bullet->angle - static_cast<double>(3.1415927f));
            bullet->angle = AddAngles(reflected, 0.0f);
            bullet->position.x = static_cast<float>(384.0 - bullet->position.x);
        }
        return 1;
    }
    return 0;
}
int __stdcall ReflectBulletTop(BulletTransformView *bullet)
{
    if (bullet->position.y < 0.0f)
    {
        if (!(bullet->bounceFlags & 0x10))
        {
            bullet->angle = -bullet->angle;
            bullet->position.y = -bullet->position.y;
        }
        return 1;
    }
    return 0;
}
int __stdcall ReflectBulletBottom(BulletTransformView *bullet)
{
    if (bullet->position.y >= 448.0)
    {
        if (!(bullet->bounceFlags & 0x10))
        {
            bullet->angle = -bullet->angle;
            bullet->position.y = static_cast<float>((448.0 - bullet->position.y) + 448.0);
        }
        return 1;
    }
    return 0;
}

int __stdcall StepBulletBounce(BulletTransformView *bullet)
{
    if (IsBulletOutsideMargin(&bullet->position, 0.0f, 0.0f))
    {
        bool reflected = false;
        if ((bullet->bounceFlags & 1) && ReflectBulletTop(bullet)) reflected = true;
        if ((bullet->bounceFlags & 2) && ReflectBulletBottom(bullet)) reflected = true;
        if ((bullet->bounceFlags & 8) && ReflectBulletRight(bullet)) reflected = true;
        if ((bullet->bounceFlags & 4) && ReflectBulletLeft(bullet)) reflected = true;
        if (bullet->bounceSpeed > -990.0) bullet->speed = bullet->bounceSpeed;
        bullet->velocity.FromAngleMagnitude(bullet->angle, bullet->speed);
        if (reflected)
        {
            ++bullet->bouncesCompleted;
            if (bullet->transformSound >= 0) g_BulletSoundPlayer.Play(bullet->transformSound);
        }
        if (bullet->bouncesCompleted >= bullet->bounceLimit)
        {
            bullet->activeFlags &= ~0x100u;
            return 1;
        }
    }
    return 0;
}

int __stdcall StepBulletWrap0(BulletTransformView *bullet)
{
    if (!IsBulletFullyOutside(&bullet->position, bullet->sprite->width, bullet->sprite->height))
        return 0;
    if (bullet->position.x < -192.0f)
        bullet->position.x = static_cast<float>(bullet->sprite->width + 384.0 + bullet->position.x);
    else if (bullet->position.x > 192.0f)
        bullet->position.x = static_cast<float>(bullet->position.x - (bullet->sprite->width + 384.0));
    else goto finished;
    AddStageTimer(&bullet->wrapTime0, -1.0f);
    if (bullet->transformSound >= 0) g_BulletSoundPlayer.Play(bullet->transformSound);
finished:
    if (bullet->wrapTime0.current <= 0)
    {
        bullet->activeFlags ^= 0x20000;
        return 1;
    }
    return 0;
}
int __stdcall StepBulletWrap1(BulletTransformView *bullet)
{
    if (!IsBulletFullyOutside(&bullet->position, bullet->sprite->width, bullet->sprite->height))
        return 0;
    if (bullet->position.y < 0.0f)
        bullet->position.y = static_cast<float>(bullet->sprite->height + 448.0 + bullet->position.y);
    else if (bullet->position.y > 448.0)
        bullet->position.y = static_cast<float>(bullet->position.y - (bullet->sprite->height + 448.0));
    else goto finished;
    AddStageTimer(&bullet->wrapTime1, -1.0f);
    if (bullet->transformSound >= 0) g_BulletSoundPlayer.Play(bullet->transformSound);
finished:
    if (bullet->wrapTime1.current <= 0)
    {
        bullet->activeFlags ^= 0x40000;
        return 1;
    }
    return 0;
}

int __stdcall StepBulletPositionTween(BulletTransformView *bullet)
{
    if (bullet->moveTime.current >= bullet->moveDuration)
    {
        bullet->activeFlags &= ~0x2000000u;
        float speed = bullet->moveInitialSpeed;
        bullet->speed = speed;
        bullet->position = bullet->moveTarget;
        bullet->velocity.FromAngleMagnitude(bullet->angle, speed);
        bullet->velocity.z = 0.0f;
        return 1;
    }
    if (bullet->moveTime.current == 0) bullet->positionTween.initial = bullet->position;
    BulletVectorView previous = bullet->position;
    CameraVector next = StepStageVectorTween(reinterpret_cast<StageVectorTween *>(&bullet->positionTween));
    bullet->velocity.x = next.x - previous.x;
    bullet->velocity.y = next.y - previous.y;
    bullet->velocity.z = next.z - previous.z;
    if (fabsf(bullet->velocity.x) > static_cast<double>(0.0001f) ||
        fabsf(bullet->velocity.y) > static_cast<double>(0.0001f))
        bullet->angle = static_cast<float>(atan2(bullet->velocity.y, bullet->velocity.x));
    bullet->velocity.z = 0.0f;
    AdvanceStageTimer(&bullet->moveTime);
    return 0;
}

int __stdcall StepBulletAngleSpeed(BulletTransformView *bullet)
{
    if (bullet->angleSpeedTime.current >= bullet->angleSpeedDuration)
    {
        bullet->activeFlags &= ~0xau;
        return 1;
    }
    BulletVectorView delta = {bullet->angleSpeedVector.x * g_AnimationTimeScale,
        bullet->angleSpeedVector.y * g_AnimationTimeScale,
        g_AnimationTimeScale * bullet->angleSpeedVector.z};
    bullet->position.x += delta.x;
    bullet->position.y += delta.y;
    bullet->position.z = delta.z + bullet->position.z;
    SetStageTimer(&bullet->angleSpeedTime, 0);
    return 0;
}

static __forceinline float Cross(BulletDirection2 direction, BulletDirection2 corner)
{ return direction.x * corner.y - direction.y * corner.x; }
static __forceinline float Dot(BulletDirection2 direction, BulletDirection2 corner)
{ return direction.x * corner.x + direction.y * corner.y; }

int __stdcall StepBulletSpecial(BulletTransformView *bullet)
{
    AddStageTimer(&bullet->specialTime, -1.0f);
    if (bullet->specialArgument &&
        IsBulletFullyOutside(&bullet->position, bullet->sprite->width, bullet->sprite->height))
    {
        BulletDirection2 direction;
        direction.FromAngleMagnitude(bullet->angle, 1.0f);
        BulletDirection2 corner;
        float cross[4], dot[4];
        corner.x = static_cast<float>((-384.0 - bullet->sprite->width) * 0.5 - bullet->position.x);
        corner.y = static_cast<float>((-448.0 - bullet->sprite->height) * 0.5 + 224.0 - bullet->position.y);
        D3DXVec2Normalize(&corner, &corner);
        cross[0] = Cross(direction, corner);
        dot[0] = Dot(direction, corner);
        corner.x = static_cast<float>((bullet->sprite->width + 384.0) * 0.5 - bullet->position.x);
        corner.y = static_cast<float>((-448.0 - bullet->sprite->height) * 0.5 + 224.0 - bullet->position.y);
        D3DXVec2Normalize(&corner, &corner);
        cross[1] = Cross(direction, corner);
        dot[1] = Dot(direction, corner);
        corner.x = static_cast<float>((-384.0 - bullet->sprite->width) * 0.5 - bullet->position.x);
        corner.y = static_cast<float>((bullet->sprite->height + 448.0) * 0.5 + 224.0 - bullet->position.y);
        D3DXVec2Normalize(&corner, &corner);
        cross[2] = Cross(direction, corner);
        dot[2] = Dot(direction, corner);
        corner.x = static_cast<float>((bullet->sprite->width + 384.0) * 0.5 - bullet->position.x);
        corner.y = static_cast<float>((bullet->sprite->height + 448.0) * 0.5 + 224.0 - bullet->position.y);
        D3DXVec2Normalize(&corner, &corner);
        cross[3] = Cross(direction, corner);
        dot[3] = Dot(direction, corner);
        float left = -999.0f;
        if (cross[0] <= 0.0f && dot[0] > -999.0 && dot[0] >= 0.0f) left = dot[0];
        if (cross[1] <= 0.0f && left < dot[1] && dot[1] >= 0.0f) left = dot[1];
        if (cross[2] <= 0.0f && left < dot[2] && dot[2] >= 0.0f) left = dot[2];
        if (cross[3] <= 0.0f && left < dot[3] && dot[3] >= 0.0f) left = dot[3];
        float right = -999.0f;
        if (cross[0] >= 0.0f && dot[0] > -999.0 && dot[0] >= 0.0f) right = dot[0];
        if (cross[1] >= 0.0f && right < dot[1] && dot[1] >= 0.0f) right = dot[1];
        if (cross[2] >= 0.0f && right < dot[2] && dot[2] >= 0.0f) right = dot[2];
        if (cross[3] >= 0.0f && right < dot[3] && dot[3] >= 0.0f) right = dot[3];
        if (left < -998.0 || right < -998.0) goto finished;
    }
    if (bullet->specialTime.current > 0) return 0;
finished:
    bullet->activeFlags ^= 0x400;
    return 1;
}
