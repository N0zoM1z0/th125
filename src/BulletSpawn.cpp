#include "BulletSpawn.hpp"
#include "BulletUpdate.hpp"
#include "PlayerLifecycle.hpp"
#include "AngleMath.hpp"
#include "Random.hpp"
#include <string.h>

static __forceinline float SpawnRandomFraction()
{
    return static_cast<float>(static_cast<float>(NextRandom32(&g_TextRandomState)) * 2.3283064365386963e-10);
}

static __forceinline float SpawnRandomScaled(float range)
{
    return SpawnRandomFraction() * range;
}

static __forceinline void ResetSpawnTimer(StageTimerView *time)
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

static __forceinline void SignalSpawnAnimation(CreatedAnimationVmView *vm, short interrupt)
{
    AnimationVmView *animation = reinterpret_cast<AnimationVmView *>(vm);
    if (animation->interruptCallback)
        animation->interruptCallback(animation, interrupt);
    animation->pendingInterrupt = interrupt;
}

int __stdcall SpawnSingleBullet(BulletManagerTransformView *manager,
    BulletSpawnPattern *pattern, int index1, int index2, float angleToPlayer)
{
    BulletTransformView *bullet = manager->bulletCursor;
    int i;
    for (i = 0; i < 2000; ++i)
    {
        if (bullet->state == 0) break;
        ++bullet;
        if (bullet->state == 6) bullet = manager->bullets;
    }
    if (i >= 2000) return 1;

    float angle = 0.0f;
    float speed = pattern->count2 > 1 ? pattern->speed1 -
        (pattern->speed1 - pattern->speed2) * index2 / (pattern->count2 - 1) :
        pattern->speed1;
    switch (pattern->aimMode)
    {
    case 0:
    case 1:
        angle += (pattern->count1 & 1) ?
            ((index1 + 1) / 2) * pattern->angleStep :
            (index1 / 2) * pattern->angleStep + pattern->angleStep * 0.5;
        if (index1 & 1) angle *= -1.0;
        if (pattern->aimMode == 0) angle += angleToPlayer;
        angle = pattern->angle + angle;
        break;
    case 2:
        angle += angleToPlayer;
    case 3:
        angle = static_cast<float>(index1 * static_cast<double>(6.2831855f) / pattern->count1 + angle);
        angle += index2 * pattern->angleStep + pattern->angle;
        break;
    case 4:
        angle += angleToPlayer;
    case 5:
        angle = static_cast<float>(static_cast<double>(3.1415927f) / pattern->count1 + angle);
        angle = static_cast<float>(index1 * static_cast<double>(6.2831855f) / pattern->count1 + angle);
        angle += index2 * pattern->angleStep + pattern->angle;
        break;
    case 6:
        {
            float range = pattern->angle - pattern->angleStep;
            float offset = SpawnRandomScaled(range);
            angle = pattern->angleStep + offset;
        }
        break;
    case 7:
        {
            float range = pattern->speed1 - pattern->speed2;
            float offset = SpawnRandomScaled(range);
            speed = offset + pattern->speed2;
            angle = static_cast<float>(index1 * static_cast<double>(6.2831855f) / pattern->count1 + 0.0);
            angle += index2 * pattern->angleStep + pattern->angle;
        }
        break;
    case 8:
        {
            float range = pattern->angle - pattern->angleStep;
            float offset = SpawnRandomScaled(range);
            angle = pattern->angleStep + offset;
            range = pattern->speed1 - pattern->speed2;
            offset = SpawnRandomScaled(range);
            speed = offset + pattern->speed2;
        }
        break;
    }
    bullet->speed = speed;
    bullet->angle = AddAngles(angle, 0.0f);
    bullet->position = pattern->position;
    if (pattern->spawnRadius != 0.0f)
    {
        BulletVectorView offset;
        offset.FromAngleMagnitude(bullet->angle, pattern->spawnRadius);
        bullet->position.x = offset.x + bullet->position.x;
        bullet->position.y += offset.y;
    }
    bullet->position.z = 0.1f;
    if (manager->spawnExclusionDistanceSquared > 0.0f)
    {
        // Round the squared distance, not the individual coordinate differences.
        const double y = static_cast<double>(bullet->position.y) - g_PlayerSystem->position.y;
        const double x = static_cast<double>(bullet->position.x) - g_PlayerSystem->position.x;
        if (manager->spawnExclusionDistanceSquared > static_cast<float>(x * x + y * y)) return -1;
    }
    bullet->flags |= 1;
    bullet->state = 1;
    ResetSpawnTimer(&bullet->despawnTime);
    ResetSpawnTimer(&bullet->lifetime);
    bullet->scale = 1.0f;
    bullet->offscreenCullDelay = 0;
    bullet->scalarTween.duration = 0;
    bullet->velocity.FromAngleMagnitude(angle, speed);
    bullet->activeFlags = pattern->flags;
    bullet->color = pattern->color;
    bullet->type = static_cast<short>(pattern->type);
    bullet->flags = (bullet->flags & ~12u) | 2;
    bullet->spawnReset51c = 0;
    CreatedAnimationVmView *vm = reinterpret_cast<CreatedAnimationVmView *>(bullet->vmPrefix);
    ResetCreatedAnimationVm(vm);
    bullet->vmCallback = SynchronizeBulletAnimation;
    bullet->vmCallbackOwner = bullet;
    InitializeBulletAnimation(vm, manager->document,
        g_BulletSprites[static_cast<short>(pattern->type)].script);
    bullet->flags |= 0x10;
    bullet->spriteMetadata = &g_BulletSprites[static_cast<short>(pattern->type)];
    switch (g_BulletSprites[static_cast<short>(pattern->type)].despawnMode)
    {
    case 0: bullet->despawnScript = pattern->color * 2 + 4; break;
    case 1: bullet->despawnScript = g_BulletDespawnScripts[pattern->color]; break;
    case 2: bullet->flags |= 0x10; bullet->despawnScript = -1; break;
    case 3: bullet->despawnScript = 16; break;
    case 4: bullet->despawnScript = 6; break;
    case 6:
        {
            const int script = *reinterpret_cast<const int *>(
            reinterpret_cast<const unsigned char *>(&g_BulletSprites[static_cast<short>(pattern->type)]) + 0x10 + pattern->color * 0x10);
            bullet->flags |= 0x10;
            bullet->despawnScript = script;
        }
        break;
    }
    bullet->drawBucketIndex = *reinterpret_cast<const unsigned int *>(
        reinterpret_cast<const unsigned char *>(&g_BulletSprites[static_cast<short>(pattern->type)]) + 0x108);
    bullet->transformSound = pattern->transformSound;
    bullet->collisionDelay = 5;
    bullet->radius = bullet->radiusCopy = g_BulletSprites[static_cast<short>(pattern->type)].radius;
    bullet->initialTransformFlags = pattern->flags;
    bullet->activeFlags = 0;
    bullet->transformIndex = pattern->transformStartIndex;
    memcpy(bullet->transforms, pattern->transforms, sizeof(bullet->transforms));
    if (pattern->transforms[pattern->transformStartIndex].kind == 2)
    {
        SignalSpawnAnimation(vm, static_cast<short>(static_cast<short>(pattern->transforms[pattern->transformStartIndex].argument0) + 7));
        bullet->state = 2;
        BulletVectorView offset = {static_cast<float>(bullet->velocity.x * 4.0),
            static_cast<float>(bullet->velocity.y * 4.0),
            static_cast<float>(4.0 * bullet->velocity.z)};
        bullet->position.x -= offset.x;
        bullet->position.y -= offset.y;
        bullet->position.z -= offset.z;
        ++bullet->transformIndex;
    }
    else SignalSpawnAnimation(vm, 2);
    bullet->AdvanceTransformProgram();
    ExecuteBulletAnimation(vm);
    ++bullet;
    if (bullet->state == 6) manager->bulletCursor = manager->bullets;
    else manager->bulletCursor = bullet;
    return 0;
}

int __stdcall SpawnBulletPattern(BulletSpawnPattern *pattern)
{
    BulletManagerTransformView *manager = g_BulletManager;
    float angleToPlayer = AimBulletAtPlayer(&pattern->position);
    for (int index2 = 0; index2 < pattern->count2; ++index2)
        for (int index1 = 0; index1 < pattern->count1; ++index1)
        {
            int result = SpawnSingleBullet(manager, pattern, index1, index2, angleToPlayer);
            if (result == 0) continue;
            if (result == 1) goto done;
        }
done:
    if (pattern->flags & 0x80)
        PlayPositionedBulletSound(pattern->spawnSound, pattern->position.x);
    return 0;
}
