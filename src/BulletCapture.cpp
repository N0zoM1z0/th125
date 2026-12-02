#include "BulletCapture.hpp"
#include "BulletUpdate.hpp"
#include "MainRuntime.hpp"
#include "StageTween.hpp"

void __stdcall RemoveBullet(BulletTransformView *bullet)
{
    bullet->state = 0;
    SetStageTimer(&bullet->despawnTime, 0);
    SetStageTimer(&bullet->lifetime, 0);
}

static __forceinline AnimationVmId CreateCapturedEffect(AnimationDocumentView *document,
    const BulletVectorView *position)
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
        vm->position.x = vm->position.y = vm->position.z = 0.0f;
    else
    {
        vm->position.x = position->x + 128.0 + 192.0;
        vm->position.y = position->y + 16.0;
        vm->position.z = position->z;
    }
    InitializeDocumentAnimation(vm, document, 0x62);
    AnimationVmId id = AppendActiveAnimation(vm);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    return id;
}

int __stdcall ClearCapturedBullets(BulletManagerTransformView *manager)
{
    float halfX = static_cast<float>(manager->captureSize.x * 0.5);
    float halfY = static_cast<float>(manager->captureSize.y * 0.5);
    float minX = manager->capturePosition.x - halfX;
    float minY = manager->capturePosition.y - halfY;
    float maxX = manager->capturePosition.x + halfX;
    float maxY = halfY + manager->capturePosition.y;
    BulletTransformView *bullet = manager->bullets;
    for (int i = 0; i < 2000; ++i, ++bullet)
    {
        if (bullet->state == 0 || bullet->state == 3) continue;
        if ((bullet->flags & 0x20) || bullet->offscreenCullDelay) continue;
        float bulletMinX = static_cast<float>(bullet->position.x - bullet->radius * 0.5);
        float bulletMinY = static_cast<float>(bullet->position.y - bullet->radiusCopy * 0.5);
        float bulletMaxX = static_cast<float>(bullet->position.x + bullet->radius * 0.5);
        float bulletMaxY = static_cast<float>(bullet->radiusCopy * 0.5 + bullet->position.y);
        if (bulletMaxX < minX || bulletMinX > maxX || bulletMaxY < minY || bulletMinY > maxY)
            continue;
        RemoveBullet(bullet);
        AnimationVmId id = CreateCapturedEffect(manager->document, &bullet->position);
        CreatedAnimationVmView *vm = reinterpret_cast<CreatedAnimationVmView *>(
            g_AnimationManager->FindVm(id.value));
        if (bullet->sprite)
        {
            if (bullet->sprite->width <= 16.0f) vm->default3c4 = g_BulletCaptureColors16[bullet->color];
            else if (bullet->sprite->width <= 32.0f) vm->default3c4 = g_BulletCaptureColors8[bullet->color];
            else vm->default3c4 = g_BulletCaptureColors4[bullet->color];
        }
        bullet->nextCaptured = 0;
        SpawnBulletReward(&bullet->position, vm->default3c4);
    }
    return 0;
}
