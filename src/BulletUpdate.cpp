#include "BulletUpdate.hpp"
#include "AnimationVmPlacement.hpp"
#include "SceneLifecycle.hpp"
#include "MainRuntime.hpp"
#include "StageTimerAdd.hpp"

int __stdcall AdvanceStageTimer(StageTimerView *time);

static __forceinline BulletVectorView BulletDisplacement(BulletTransformView *bullet)
{
    BulletVectorView result = {g_AnimationTimeScale * bullet->velocity.x,
        bullet->velocity.y * g_AnimationTimeScale,
        bullet->velocity.z * g_AnimationTimeScale};
    return result;
}

static __forceinline int CheckBulletCollision(BulletTransformView *bullet)
{
    const BulletVectorView *position = &bullet->position;
    float radius;
    if (!(bullet->flags & 0x40))
    {
        if (!(bullet->flags & 0x10))
            return CheckBulletRectangle(position,
                reinterpret_cast<const BulletCollisionSize *>(&bullet->radius));
        radius = bullet->radius;
    }
    else if (!(bullet->flags & 0x10))
    {
        const float scale = bullet->scale;
        BulletCollisionSize scaled = {scale * bullet->radius, scale * bullet->radiusCopy};
        return CheckBulletRectangle(position, &scaled);
    }
    else return CheckBulletCircle(position, bullet->scale * bullet->radius);
    return CheckBulletCircle(position, radius);
}

static __forceinline AnimationVmId CreateBulletDeathEffect(AnimationDocumentView *document,
    const BulletVectorView *position, int script)
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    ++reinterpret_cast<AnimationCreationDocumentView *>(document)->creationCount;
    CreatedAnimationVmView *vm = AllocateAnimationVm();
    vm->flags2 |= 2;
    vm->layer = 23;
    if (!position)
    {
        CameraVector origin;
        origin.x = 0.0f;
        origin.y = 0.0f;
        origin.z = 0.0f;
        vm->position = origin;
    }
    else
    {
        vm->position.x = position->x + 128.0 + 192.0;
        vm->position.y = position->y + 16.0;
        vm->position.z = position->z;
    }
    InitializeDocumentAnimation(vm, document, script);
    AnimationVmId id = AppendActiveAnimation(vm);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    return id;
}

static __forceinline void FadeBulletDeathEffect(BulletTransformView *bullet, int script)
{
    unsigned int value = CreateBulletDeathEffect(g_BulletManager->document, &bullet->position, script).value;
    AnimationVmId id(value);
    BulletVectorView displacement = BulletDisplacement(bullet);
    BulletVectorView target = {displacement.x * 10.0, displacement.y * 10.0,
        10.0 * displacement.z};
    AnimationVmView *vm = ResolveAnimationVmId(id);
    SetBulletEffectTween(vm, &g_BulletTweenZero, &target, 30, 6);
}

static __forceinline void RestoreCapturedBullet(BulletTransformView *bullet)
{
    bullet->type = 21;
    bullet->color = 6;
    bullet->radiusCopy = g_BulletSprites[21].radius;
    bullet->radius = bullet->radiusCopy;
    CreatedAnimationVmView *vm = reinterpret_cast<CreatedAnimationVmView *>(bullet->vmPrefix);
    ResetCreatedAnimationVm(vm);
    bullet->vmCallback = SynchronizeBulletAnimation;
    bullet->vmCallbackOwner = bullet;
    InitializeBulletAnimation(vm, g_BulletManager->document, g_BulletSprites[21].script);
    bullet->flags |= 0x10;
    switch (g_BulletSprites[bullet->type].despawnMode)
    {
    case 0: bullet->despawnScript = bullet->color * 2 + 4; break;
    case 1: bullet->despawnScript = g_BulletDespawnScripts[bullet->color]; break;
    case 2: bullet->despawnScript = -1; bullet->flags |= 0x10; break;
    case 3: bullet->despawnScript = 16; break;
    case 4: bullet->despawnScript = 6; break;
    case 5: bullet->despawnScript = 12; break;
    case 6:
    {
        const int script = *reinterpret_cast<const int *>(reinterpret_cast<const unsigned char *>(
            &g_BulletSprites[bullet->type]) + 0x10 + bullet->color * 0x10);
        bullet->flags |= 0x10;
        bullet->despawnScript = script;
        break;
    }
    }
    bullet->flags &= ~0x80u;
    bullet->state = 1;
}

static __forceinline void ScatterCapturedBullet(BulletTransformView *bullet,
    int count, float radius, bool scaled = false, bool localXFirst = false)
{
    for (int i = 0; i < count; ++i)
    {
        float magnitude = scaled ? static_cast<float>(
            NextBulletRandomFloat(&g_TextRandomState) * static_cast<double>(radius) * static_cast<double>(0.4f)) :
            static_cast<float>(NextBulletRandomFloat(&g_TextRandomState) * static_cast<double>(radius));
        BulletVectorView position;
        position.FromAngleMagnitude(NextBulletRandomAngle(), magnitude);
        position.x = localXFirst ? position.x + bullet->position.x : bullet->position.x + position.x;
        const BulletVectorView *origin = &bullet->position;
        position.y += origin->y;
        position.z = 0.0f;
        SpawnBulletReward(&position, -1);
    }
}

static __forceinline CreatedAnimationVmView *BulletAnimation(BulletTransformView *bullet)
{
    return reinterpret_cast<CreatedAnimationVmView *>(bullet->vmPrefix);
}

int __stdcall UpdateBullet(BulletTransformView *bullet)
{
    AdvanceStageTimer(&bullet->lifetime);
    if (bullet->flags & 8)
    {
        RemoveBullet(bullet);
        return -1;
    }
    if (g_SceneController->flags & 2)
    {
        if (bullet->state != 5 || bullet->despawnTime.current < 3) goto animate;
        if (bullet->despawnTime.current == 3)
        {
            const BulletVectorView *position = &bullet->position;
            if (!IsBulletOutsideMargin(position, 32.0f, 32.0f))
            {
                float width = bullet->sprite->width * bullet->scale;
                if (width <= 16.0f)
                    SpawnBulletReward(position, -1);
                else if (width <= 32.0f)
                    ScatterCapturedBullet(bullet, 2, 12.0);
                else if (width <= 64.0f)
                    ScatterCapturedBullet(bullet, 4, 26.0, false, true);
                else
                    ScatterCapturedBullet(bullet, static_cast<int>(width) / 16, width, true);
            }
            const int script = bullet->despawnScript;
            if (script >= 0) CreateBulletDeathEffect(g_BulletManager->document, position, script);
            if (bullet->flags & 0x80) RestoreCapturedBullet(bullet);
            else SignalBulletAnimation(BulletAnimation(bullet), 1);
        }
        {
            BulletVectorView displacement = BulletDisplacement(bullet);
            BulletVectorView half = {displacement.x * 0.5, displacement.y * 0.5,
                0.5 * displacement.z};
            bullet->position.x += half.x;
            bullet->position.y = half.y + bullet->position.y;
            bullet->position.z = half.z + bullet->position.z;
        }
        goto animate;
    }

    if (bullet->activeFlags & 0x40000000)
    {
        float scale = StepBulletScale(&bullet->scalarTween);
        bullet->scale = scale;
        if (!bullet->scalarTween.duration)
        {
            bullet->activeFlags &= ~0x40000000u;
            if (scale == 1.0f) bullet->flags &= ~0x40u;
        }
    }
    switch (static_cast<unsigned short>(bullet->state))
    {
    case 2:
        {
            BulletVectorView displacement = BulletDisplacement(bullet);
            BulletVectorView half = {displacement.x * 0.5, displacement.y * 0.5,
                0.5 * displacement.z};
            BulletVectorView *position = &bullet->position;
            position->x += half.x;
            position->y += half.y;
            position->z = half.z + position->z;
        }
        if (bullet->despawnTime.current >= 8 && (bullet->flags & 2))
        {
            int hit = CheckBulletCollision(bullet);
            if (hit == 1)
            {
                bullet->state = 3;
                SignalBulletAnimation(BulletAnimation(bullet), 1);
                const int script = bullet->despawnScript;
                if (script >= 0) CreateBulletDeathEffect(g_BulletManager->document, &bullet->position, script);
                break;
            }
            if (hit == 2 && !(bullet->flags & 4)) bullet->flags |= 4;
        }
        if (!bullet->animationActivated) break;
        bullet->state = 1;
        // A ready spawn continues into the active state during this tick.
    case 1:
    {
        int progressed;
        do
        {
            bullet->AdvanceTransformProgram();
            if (!bullet->activeFlags) break;
            progressed = 0;
            if (bullet->activeFlags & 1) progressed += StepBulletDeceleration(bullet);
            if (bullet->activeFlags & 4) progressed += StepBulletVectorAcceleration(bullet);
            if (bullet->activeFlags & 0x20000000) progressed += StepBulletSpeedChange(bullet);
            if (bullet->activeFlags & 8) progressed += StepBulletPolarAcceleration(bullet);
            if (bullet->activeFlags & 0x10) progressed += StepBulletRelativeDirection(bullet);
            if (bullet->activeFlags & 0x40) progressed += StepBulletAbsoluteDirection(bullet);
            if (bullet->activeFlags & 0x20) progressed += StepBulletAimedDirection(bullet);
            if (bullet->activeFlags & 0x100) progressed += StepBulletBounce(bullet);
            if (bullet->activeFlags & 0x2000000) progressed += StepBulletPositionTween(bullet);
            if (bullet->activeFlags & 0x8000000) progressed += StepBulletAngleSpeed(bullet);
            if (bullet->activeFlags & 0x400) progressed += StepBulletSpecial(bullet);
            if (bullet->activeFlags & 0x1000)
            {
                if (bullet->waitTime.current <= 0)
                {
                    bullet->activeFlags ^= 0x1000;
                    ++progressed;
                }
                else AddStageTimer(&bullet->waitTime, -1.0f);
            }
            if (bullet->offscreenCullDelay) --bullet->offscreenCullDelay;
        } while (progressed);
        {
            BulletVectorView displacement = BulletDisplacement(bullet);
            bullet->position.x = displacement.x + bullet->position.x;
            bullet->position.y = displacement.y + bullet->position.y;
            bullet->position.z += displacement.z;
        }
        if (bullet->flags & 2)
        {
            int hit = CheckBulletCollision(bullet);
            if (hit == 1)
            {
                bullet->state = 3;
                SignalBulletAnimation(BulletAnimation(bullet), 1);
                const int script = bullet->despawnScript;
                if (script >= 0) FadeBulletDeathEffect(bullet, script);
            }
            else if (hit == 2 && !(bullet->flags & 4)) bullet->flags |= 4;
        }
        break;
    }
    case 3:
        {
            BulletVectorView displacement = BulletDisplacement(bullet);
            BulletVectorView half = {displacement.x * 0.5, displacement.y * 0.5,
                0.5 * displacement.z};
            bullet->position.x = half.x + bullet->position.x;
            bullet->position.y += half.y;
            bullet->position.z = half.z + bullet->position.z;
        }
        break;
    case 5:
        if (bullet->despawnTime.current >= 3)
        {
            if (bullet->despawnTime.current == 3)
            {
                SignalBulletAnimation(BulletAnimation(bullet), 1);
                const int script = bullet->despawnScript;
                if (script >= 0) FadeBulletDeathEffect(bullet, script);
            }
            BulletVectorView displacement = BulletDisplacement(bullet);
            BulletVectorView half = {displacement.x * 0.5, displacement.y * 0.5,
                0.5 * displacement.z};
            bullet->position.x = half.x + bullet->position.x;
            bullet->position.y = half.y + bullet->position.y;
            bullet->position.z += half.z;
        }
        break;
    }
    if (bullet->sprite)
    {
        if (bullet->activeFlags & 0x20000) StepBulletWrap0(bullet);
        if (bullet->activeFlags & 0x40000) StepBulletWrap1(bullet);
        if (!(bullet->activeFlags & 0x400) && bullet->collisionDelay < 1 &&
            IsBulletOutside(&bullet->position, bullet->sprite->width, bullet->sprite->height))
            goto remove;
    }
    if (bullet->offscreenCullDelay) --bullet->offscreenCullDelay;
    if (bullet->collisionDelay > 0) --bullet->collisionDelay;
animate:
    if (!ExecuteBulletAnimation(BulletAnimation(bullet))) return 0;
remove:
    RemoveBullet(bullet);
    return -1;
}
