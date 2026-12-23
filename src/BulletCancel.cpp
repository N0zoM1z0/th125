#include "BulletCancel.hpp"
#include "BulletUpdate.hpp"
#include "MainRuntime.hpp"
#include "StageTween.hpp"

static __forceinline void SignalBulletCancel(BulletTransformView *bullet)
{
    AnimationVmView *vm = reinterpret_cast<AnimationVmView *>(bullet->vmPrefix);
    if (vm->interruptCallback) vm->interruptCallback(vm, 1);
    vm->pendingInterrupt = 1;
}

static __forceinline AnimationVmId CreateCancelEffect(BulletTransformView *bullet, int script)
{
    AnimationDocumentView *document = g_BulletManager->document;
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    ++reinterpret_cast<AnimationCreationDocumentView *>(document)->creationCount;
    CreatedAnimationVmView *vm = AllocateAnimationVm();
    vm->flags2 |= 2;
    vm->layer = 23;
    const BulletVectorView *position = &bullet->position;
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
    AnimationVmId id;
    id = AppendActiveAnimation(vm);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    return id;
}

int __stdcall BeginBulletDespawn(BulletTransformView *bullet)
{
    if (bullet->state != 2 && bullet->state != 1) return 0;
    bullet->state = 3;
    SignalBulletCancel(bullet);
    int script = bullet->despawnScript;
    if (script >= 0)
    {
        AnimationVmId id = CreateCancelEffect(bullet, script);
        BulletVectorView displacement = {g_AnimationTimeScale * bullet->velocity.x,
            bullet->velocity.y * g_AnimationTimeScale, g_AnimationTimeScale * bullet->velocity.z};
        BulletVectorView target = {static_cast<float>(displacement.x * 10.0),
            static_cast<float>(displacement.y * 10.0), static_cast<float>(10.0 * displacement.z)};
        AnimationVmView *vm = g_AnimationManager->FindVm(id.value);
        SetBulletEffectTween(vm, &g_BulletTweenZero, &target, 30, 6);
    }
    SetStageTimer(&bullet->despawnTime, 0);
    return 1;
}

int __stdcall BeginBulletCaptureRestore(BulletTransformView *bullet)
{
    if (bullet->state != 2 && bullet->state != 1) return 0;
    bullet->state = 5;
    SetStageTimer(&bullet->despawnTime, 0);
    return 1;
}

static __forceinline void CancelBulletAtHalfStep(BulletTransformView *bullet, bool rectangleOrder)
{
    SignalBulletCancel(bullet);
    int script = bullet->despawnScript;
    if (script >= 0) CreateCancelEffect(bullet, script);
    BulletVectorView displacement = {g_AnimationTimeScale * bullet->velocity.x,
        bullet->velocity.y * g_AnimationTimeScale, g_AnimationTimeScale * bullet->velocity.z};
    BulletVectorView half = {static_cast<float>(displacement.x * 0.5),
        static_cast<float>(displacement.y * 0.5), static_cast<float>(0.5 * displacement.z)};
    bullet->position.x = rectangleOrder ? bullet->position.x + half.x : half.x + bullet->position.x;
    bullet->position.y = rectangleOrder ? half.y + bullet->position.y : bullet->position.y + half.y;
    bullet->position.z = rectangleOrder ? half.z + bullet->position.z : bullet->position.z + half.z;
    bullet->state = 4;
    SetStageTimer(&bullet->despawnTime, 0);
}

static __forceinline int CancelNear(const BulletVectorView *position, float radius, bool cullableOnly)
{
    BulletTransformView *bullet = g_BulletManager->bullets;
    for (int i = 0; i < 2000; ++i, ++bullet)
    {
        if (bullet->state != 2 && bullet->state != 1) continue;
        if (cullableOnly && bullet->offscreenCullDelay) continue;
        float x = bullet->position.x - position->x;
        float y = bullet->position.y - position->y;
        float reach = static_cast<float>(bullet->radius * 0.5 + radius);
        float distance = x * x + y * y;
        if (!(distance > reach * reach)) CancelBulletAtHalfStep(bullet, false);
    }
    return 0;
}
int __stdcall CancelBulletsNear(const BulletVectorView *position, float radius)
{ return CancelNear(position, radius, false); }
int __stdcall CancelCullableBulletsNear(const BulletVectorView *position, float radius)
{ return CancelNear(position, radius, true); }

static __forceinline bool IsCapturedBullet(BulletTransformView *bullet,
    const BulletVectorView *position, const BulletVectorView *size, float angle)
{
    float radius = bullet->scale * bullet->radius;
    return CheckRotatedCaptureCircle(position->x, position->y, size->x, size->y,
        angle, bullet->position.x, bullet->position.y, radius) &&
        CheckRotatedCaptureCircle(0.0f, 224.0f, 384.0f, 448.0f, 0.0f,
            bullet->position.x, bullet->position.y, radius);
}
int __stdcall CancelBulletsInRectangle(const BulletVectorView *position,
    const BulletVectorView *size, float angle)
{
    g_BulletManager->capturePosition = *position;
    g_BulletManager->captureSize = *size;
    BulletTransformView *bullet = g_BulletManager->bullets;
    for (int i = 0; i < 2000; ++i, ++bullet)
    {
        if (bullet->state != 2 && bullet->state != 1) continue;
        if (bullet->offscreenCullDelay) continue;
        if (IsCapturedBullet(bullet, position, size, angle)) CancelBulletAtHalfStep(bullet, true);
    }
    return 0;
}

BulletTransformView *__stdcall SelectCapturedBullets(const BulletVectorView *position,
    const BulletVectorView *size, float angle)
{
    BulletTransformView *bullet = g_BulletManager->bullets;
    BulletTransformView *first = 0, *previous = 0;
    g_BulletManager->capturePosition = *position;
    g_BulletManager->captureSize = *size;
    for (int i = 0; i < 2000; ++i, ++bullet)
    {
        if (bullet->state != 2 && bullet->state != 1) continue;
        if (bullet->flags & 0x20) continue;
        if (!IsCapturedBullet(bullet, position, size, angle)) continue;
        if (!first) first = bullet;
        else previous->nextCaptured = bullet;
        bullet->vmFlags2 &= ~0xc0u;
        bullet->nextCaptured = 0;
        previous = bullet;
    }
    return first;
}

int __stdcall CountNearbyBulletPoints(const BulletVectorView *position, float radius)
{
    int total = 0;
    BulletTransformView *bullet = g_BulletManager->bullets;
    for (int i = 0; i < 2000; ++i, ++bullet)
    {
        if (bullet->state == 0 || bullet->state == 3) continue;
        int points = 0;
        float distance = (bullet->position.x - position->x) * (bullet->position.x - position->x) +
            (bullet->position.y - position->y) * (bullet->position.y - position->y);
        if (distance < (bullet->radius + radius) * (bullet->radius + radius))
        {
            if (bullet->sprite->width <= 8.0f) points = 1;
            else if (bullet->sprite->width <= 16.0f) points = 1;
            else if (bullet->sprite->width <= 32.0f) points = 2;
            else points = 4;
            if (distance < (bullet->radius + 2.0) * (bullet->radius + 2.0)) points *= 4;
            else if (distance < (bullet->radius + 4.0) * (bullet->radius + 4.0)) points *= 3;
            else if (distance < (bullet->radius + 8.0) * (bullet->radius + 8.0)) points *= 2;
        }
        total += points;
    }
    return total;
}
