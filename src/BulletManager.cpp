#include "BulletManager.hpp"
#include "SceneLifecycle.hpp"
#include "AngleMath.hpp"

static __forceinline void AdvanceBulletManagerTimer(StageTimerView *time)
{
    int current = time->current;
    time->previous = current;
    if (*time->scale > static_cast<double>(0.99f) && *time->scale < 1.01f)
    {
        time->current = static_cast<int>(static_cast<unsigned int>(current) + 1);
        time->fraction = static_cast<float>(time->fraction + 1.0);
    }
    else
    {
        time->fraction = *time->scale + time->fraction;
        time->current = static_cast<int>(time->fraction);
    }
}

int __stdcall UpdateBulletManager(BulletManagerTransformView *manager)
{
    BulletTransformView *bullet = manager->bullets;
    manager->activeBulletCount = 0;
    manager->drawHeads[0] = manager->drawHeads[1] = manager->drawHeads[2] =
        manager->drawHeads[3] = manager->drawHeads[4] = manager->drawHeads[5] = 0;
    manager->drawTails[0] = manager->drawTails[1] = manager->drawTails[2] =
        manager->drawTails[3] = manager->drawTails[4] = manager->drawTails[5] = 0;
    for (int i = 0; i < 2000; ++i, ++bullet)
    {
        if (bullet->state == 0) continue;
        if (!(g_SceneController && (g_SceneController->flags & 0x400)) && UpdateBullet(bullet))
            continue;
        int bucket = bullet->drawBucketIndex;
        if (manager->drawHeads[bucket]) manager->drawTails[bucket]->nextDraw = bullet;
        else manager->drawHeads[bucket] = bullet;
        manager->drawTails[bullet->drawBucketIndex] = bullet;
        bullet->nextDraw = 0;
        ++manager->activeBulletCount;
        AdvanceBulletManagerTimer(&bullet->despawnTime);
    }
    return 1;
}

// Only the rotation field is absent from the shared creation view.
struct BulletRenderRotationView
{
    unsigned char unknown000[0x2c];
    float z;
};

int __stdcall DrawBulletBucket(BulletManagerTransformView *manager, int bucket)
{
    BulletTransformView *bullet = manager->drawHeads[bucket];
    while (bullet)
    {
        CreatedAnimationVmView *vm = reinterpret_cast<CreatedAnimationVmView *>(bullet->vmPrefix);
        vm->origin.x = bullet->position.x + 128.0 + 192.0;
        vm->origin.y = bullet->position.y + 16.0;
        vm->origin.z = bullet->position.z;
        if (bullet->vmFlags & 0x40000000)
        {
            float rotation = AddAngles(bullet->angle, 1.5707964f);
            bullet->vmFlags |= 4;
            reinterpret_cast<BulletRenderRotationView *>(vm)->z = rotation;
        }
        if (bullet->flags & 0x40)
        {
            float scale = bullet->scale;
            bullet->vmFlags |= 8;
            vm->scaleX = scale;
            vm->scaleY = scale;
        }
        DrawBulletAnimation(vm, g_AnimationManager);
        bullet = bullet->nextDraw;
    }
    return 1;
}

int __fastcall BulletManagerTickCallback(void *context)
{
    if (g_SceneController)
    {
        unsigned int flags = g_SceneController->flags;
        if ((flags | (flags >> 2)) & 1) return 1;
    }
    return UpdateBulletManager(static_cast<BulletManagerTransformView *>(context));
}

int __fastcall BulletManagerDrawCallback(void *context)
{
    if (!(g_SceneController && (g_SceneController->flags & 4)))
        for (int bucket = 0; bucket < 6; ++bucket)
            DrawBulletBucket(static_cast<BulletManagerTransformView *>(context), bucket);
    return 1;
}
