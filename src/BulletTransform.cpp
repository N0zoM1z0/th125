#include "BulletTransform.hpp"
#include "AnimationCreation.hpp"
#include "AngleMath.hpp"
#include <string.h>

void __stdcall SetStageTimer(StageTimerView *time, int frame);

BulletSpawnPattern::BulletSpawnPattern()
{
    memset(this, 0, sizeof(*this));
    transformSound = -1;
}

static inline void ResetBulletTime(StageTimerView *time)
{
    if (!(time->flags & 1))
    {
        time->fraction = 0.0f;
        time->current = 0;
        time->previous = -999999;
        time->scale = &g_AnimationTimeScale;
        time->flags |= 1;
    }
    time->current = 0;
    time->fraction = 0.0f;
    time->previous = -1;
}

static __forceinline float SelectBulletAngle(const float &value, BulletTransformView *bullet)
{
    if (value <= -990.0) return bullet->angle;
    if (value >= 990.0) return AimBulletAtPlayer(&bullet->position);
    return value;
}

static __forceinline float OffsetBulletAim(float offset, BulletTransformView *bullet)
{
    return AddAngles(AimBulletAtPlayer(&bullet->position), offset);
}

// Kept inline so the two real sprite-reset paths retain their own dispatches.
static __forceinline void ChangeBulletSprite(BulletTransformView *bullet,
    const BulletTransformRecord *record)
{
    bullet->type = static_cast<short>(record->argument0);
    bullet->color = static_cast<short>(record->argument1);
    bullet->radius = bullet->radiusCopy = g_BulletSprites[record->argument0].radius;
    CreatedAnimationVmView *vm = reinterpret_cast<CreatedAnimationVmView *>(bullet->vmPrefix);
    ResetCreatedAnimationVm(vm);
    bullet->vmCallback = SynchronizeBulletAnimation;
    bullet->vmCallbackOwner = bullet;
    InitializeBulletAnimation(vm, g_BulletManager->document,
        g_BulletSprites[record->argument0].script);
    bullet->flags |= 0x10;
    const int type = bullet->type;
    switch (g_BulletSprites[type].despawnMode)
    {
    case 0: bullet->despawnScript = bullet->color * 2 + 4; break;
    case 1: bullet->despawnScript = g_BulletDespawnScripts[bullet->color]; break;
    case 2: bullet->despawnScript = -1; bullet->flags |= 0x10; break;
    case 3: bullet->despawnScript = 0x10; break;
    case 4: bullet->despawnScript = 6; break;
    case 5: bullet->despawnScript = 12; break;
    case 6:
        bullet->despawnScript = *reinterpret_cast<const int *>(
            reinterpret_cast<const unsigned char *>(&g_BulletSprites[type]) + 0x10 + bullet->color * 0x10);
        bullet->flags |= 0x10;
        break;
    }
}

void BulletTransformView::AdvanceTransformProgram()
{
nextRecord:
    if (transformIndex >= 18) return;
    BulletTransformRecord *record = &transforms[transformIndex];
    if (!record->kind ||
        (!record->allowWhileActive && (activeFlags & ~0x400u)) ||
        (activeFlags & record->kind)) return;

    if (record->kind == 0x80000000)
    {
        ++transformIndex;
        goto nextRecord;
    }
    switch (record->kind)
    {
    case 1:
        activeFlags |= 1;
        SetStageTimer(&decelerationTime, 0);
        decelerationZ = 0.0f;
        break;
    case 4:
        activeFlags |= 4;
        vectorMagnitude = record->value0;
        vectorAngle = SelectBulletAngle(record->value1, this);
        SetStageTimer(&vectorTime, 0);
        vectorDuration = record->argument0;
        vectorAcceleration.FromAngleMagnitude(vectorAngle, vectorMagnitude);
        if (transformIndex && transformSound >= 0) g_BulletSoundPlayer.Play(transformSound);
        break;
    case 8:
        activeFlags |= 8;
        speedDelta = record->value0;
        angleDelta = record->value1;
        SetStageTimer(&polarTime, 0);
        polarDuration = record->argument0;
        if (transformIndex && transformSound >= 0) g_BulletSoundPlayer.Play(transformSound);
        break;
    case 0x10:
    case 0x20:
    case 0x40:
        activeFlags |= record->kind;
        directionAngle = SelectBulletAngle(record->value0, this);
        directionSpeed = record->value1 > -999.0 ? record->value1 : speed;
        SetStageTimer(&directionTime, 0);
        directionInterval = record->argument0;
        directionRepeat = record->argument1;
        directionCompleted = 0;
        break;
    case 0x100:
        activeFlags |= record->kind;
        bounceSpeed = record->value0;
        bounceLimit = record->argument0;
        bouncesCompleted = 0;
        bounceFlags = record->argument1;
        break;
    case 0x200:
        offscreenCullDelay = record->argument0;
        break;
    case 0x400:
        activeFlags |= record->kind;
        SetStageTimer(&specialTime, record->argument0);
        specialArgument = record->argument1;
        break;
    case 0x800:
        ChangeBulletSprite(this, record);
        break;
    case 0x1000:
        activeFlags |= record->kind;
        SetStageTimer(&waitTime, record->argument0);
        break;
    case 0x2000:
        BeginBulletDespawn(this);
        break;
    case 0x4000:
        PlayPositionedBulletSound(record->argument0, position.x);
        break;
    case 0x20000:
        activeFlags |= record->kind;
        SetStageTimer(&wrapTime0, record->argument0);
        break;
    case 0x40000:
        activeFlags |= record->kind;
        SetStageTimer(&wrapTime1, record->argument0);
        break;
    case 0x80000:
        {
            // The high argument byte is the aim mode; bytes two and one are the
            // child type and color. The fade bit is kept across the call.
            BulletSpawnPattern pattern;
            pattern.speed1 = record->value0;
            pattern.position = position;
            pattern.speed2 = record->value1;
            pattern.aimMode = static_cast<unsigned short>(static_cast<unsigned int>(record->argument0 & 0x7f000000) >> 24);
            pattern.type = reinterpret_cast<const unsigned char *>(&record->argument0)[2];
            pattern.color = reinterpret_cast<const signed char *>(&record->argument0)[1];
            pattern.count1 = static_cast<short>(record->argument1);
            int fade = record->argument0 & 0x80000000;
            pattern.transformStartIndex = record->argument0 & 0xff;
            ++record;
            ++transformIndex;
            pattern.angle = record->value0;
            pattern.angleStep = record->value1;
            pattern.count2 = static_cast<short>(record->argument0);
            pattern.flags = record->argument1;
            memcpy(pattern.transforms, transforms, sizeof(pattern.transforms));
            SpawnBulletPattern(&pattern);
            ++transformIndex;
            if (!fade) goto nextRecord;
            BeginBulletDespawn(this);
        }
        break;
    case 0x200000:
        ownerTag = record->argument0;
        ++transformIndex;
        goto nextRecord;
    case 0x400000:
        transformIndex = record->argument0;
        goto nextRecord;
    case 0x800000:
        flags |= 0x80;
        break;
    case 0x1000000:
        ChangeBulletSprite(this, record);
        InterruptBulletAnimation(reinterpret_cast<CreatedAnimationVmView *>(vmPrefix));
        break;
    case 0x2000000:
        activeFlags |= 0x2000000;
        moveTarget.x = record->value0;
        moveTarget.y = record->value1;
        if (record->argument1 & 0x100)
        {
            moveTarget.x = position.x + moveTarget.x;
            moveTarget.y = position.y + moveTarget.y;
            moveTarget.z = position.z + moveTarget.z;
        }
        moveInitialSpeed = speed;
        moveTarget.z = 0.0f;
        moveDuration = record->argument0;
        moveMode = record->argument1 & 0xff;
        ResetBulletTime(&moveTime);
        positionTween.initial = position;
        positionTween.target = moveTarget;
        positionTween.control1 = g_BulletTweenZero;
        positionTween.control2 = g_BulletTweenZero;
        positionTween.duration = record->argument0;
        positionTween.mode = record->argument1 & 0xff;
        ResetBulletTime(&positionTween.time);
        break;
    case 0x4000000:
        if (record->value0 >= 990.0)
        {
            angle = OffsetBulletAim(static_cast<float>(record->value0 - 999.0), this);
        }
        else if (record->value0 >= -990.0) angle = record->value0;
        if (record->value1 >= -990.0) speed = record->value1;
        velocity.FromAngleMagnitude(angle, speed);
        break;
    case 0x8000000:
        activeFlags |= 0x8000000;
        angleSpeedVector.FromAngleMagnitude(record->value0, record->value1);
        angleSpeedVector.z = 0.0f;
        angleSpeedAngle = record->value0;
        angleSpeedMagnitude = record->value1;
        angleSpeedDuration = record->argument0;
        SetStageTimer(&angleSpeedTime, 0);
        break;
    case 0x10000000:
        if (record->argument0) vmFlags = (vmFlags & ~0xc0u) | 0x20;
        else vmFlags &= ~0xe0u;
        break;
    case 0x20000000:
        activeFlags |= 0x20000000;
        changeMagnitude = (record->value0 - speed) / record->argument0;
        changeAngle = SelectBulletAngle(record->value1, this);
        ResetBulletTime(&changeTime);
        changeDuration = record->argument0;
        changeVector.FromAngleMagnitude(changeAngle, changeMagnitude);
        if (transformIndex && transformSound >= 0) g_BulletSoundPlayer.Play(transformSound);
        break;
    case 0x40000000:
        activeFlags |= 0x40000000;
        scalarTween.initial = record->value0;
        scalarTween.target = record->value1;
        scalarTween.control1 = 0.0f;
        scalarTween.control2 = 0.0f;
        scalarTween.duration = record->argument0;
        scalarTween.mode = record->argument1;
        scalarTween.ResetTime();
        flags |= 0x40;
        break;
    }
    ++transformIndex;
    goto nextRecord;
}
