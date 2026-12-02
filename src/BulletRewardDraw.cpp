#include "BulletRewardDraw.hpp"
#include "BulletManager.hpp"
#include "SceneLifecycle.hpp"

struct RewardPickupOffsetView
{
    unsigned char unknown000[0x414];
    float x, y;
};

static __forceinline CreatedAnimationVmView *GetRewardPickupEffect(
    AnimationManagerView *manager, unsigned int *id)
{
    AnimationVmView *vm = manager->FindVm(*id);
    if (!vm) *id = 0;
    return reinterpret_cast<CreatedAnimationVmView *>(vm);
}

int __stdcall DrawBulletRewards(BulletRewardManagerView *manager)
{
    AnimationManagerView *animations = g_AnimationManager;
    BulletRewardView *item = manager->items;
    for (int i = 0; i < 200; ++i, ++item)
    {
        if (GetRewardPickupEffect(animations, &item->pickupEffectId))
        {
            CreatedAnimationVmView *effect = GetRewardPickupEffect(animations, &item->pickupEffectId);
            float playerX = g_PlayerSystem->position.x + 128.0 + 192.0;
            float playerY = g_PlayerSystem->position.y + 16.0;
            RewardPickupOffsetView *offset = reinterpret_cast<RewardPickupOffsetView *>(effect);
            offset->x = playerX - effect->position.x;
            offset->y = playerY - effect->position.y;
        }
        if (!item->active || item->time.current < 4) continue;
        item->vm.origin.x = item->position.x + 128.0 + 192.0;
        item->vm.origin.y = item->position.y + 16.0;
        item->vm.origin.z = item->position.z;
        DrawBulletAnimation(&item->vm, animations);
        animations = g_AnimationManager;
    }
    return 1;
}

int __fastcall BulletRewardTickCallback(void *context)
{
    unsigned int flags = g_SceneController->flags;
    if (((flags | (flags >> 2)) & 1) || (flags & 0x400)) return 1;
    return UpdateBulletRewards(static_cast<BulletRewardManagerView *>(context));
}

int __fastcall BulletRewardDrawCallback(void *context)
{
    if (g_SceneController->flags & 4) return 1;
    return DrawBulletRewards(static_cast<BulletRewardManagerView *>(context));
}
