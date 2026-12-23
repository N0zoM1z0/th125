#include "BulletRewardUpdate.hpp"
#include "GameState.hpp"
#include "SceneLifecycle.hpp"
#include "MainRuntime.hpp"
#include "BulletUpdate.hpp"

static __forceinline void AdvanceRewardTimer(StageTimerView *time)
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

static __forceinline AnimationVmId CreateRewardPickupEffect(AnimationDocumentView *document,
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
    InitializeDocumentAnimation(vm, document, 0x50);
    AnimationVmId id = AppendActiveAnimation(vm);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    return id;
}

static __forceinline void ChargeFromReward(BulletRewardManagerView *manager)
{
    BulletRewardCameraView *camera = reinterpret_cast<BulletRewardCameraView *>(g_PlayerSystem);
    float threshold;
    if (!g_GameState.playerCharacter)
        threshold = camera->flags & 1 ? 0.35f : 0.55f;
    else
        threshold = camera->flags & 1 ? 0.6f : 0.75f;
    if (camera->charge < threshold)
    {
        float amount;
        if (camera->flags & 1)
            amount = static_cast<float>((camera->photoIndex * static_cast<double>(0.0001f) +
                static_cast<double>(0.0008f)) * manager->chargeScale);
        else
            amount = static_cast<float>(manager->chargeScale * static_cast<double>(0.003f));
        AddBulletRewardCharge(amount);
    }
}

int __stdcall UpdateBulletRewards(BulletRewardManagerView *manager)
{
    BulletRewardView *item = manager->items;
    for (int i = 0; i < 200; ++i, ++item)
    {
        if (!item->active) continue;
        if (item->time.current >= 4)
        {
            if (item->time.current < 40)
            {
                float weight = static_cast<float>(40.0 - item->time.fraction);
                CameraVector delta;
                delta.x = weight * item->velocity.x;
                delta.y = item->velocity.y * weight;
                delta.z = weight * item->velocity.z;
                delta.x = static_cast<float>(delta.x * static_cast<double>(0.025f));
                delta.y = static_cast<float>(delta.y * static_cast<double>(0.025f));
                delta.z = static_cast<float>(static_cast<double>(0.025f) * delta.z);
                item->position.x += delta.x;
                item->position.y += delta.y;
                item->position.z = delta.z + item->position.z;
            }
            else
            {
                CameraVector direction;
                direction.x = g_PlayerSystem->position.x - item->position.x;
                direction.y = g_PlayerSystem->position.y - item->position.y;
                direction.z = g_PlayerSystem->position.z - item->position.z;
                float acceleration = item->acceleration;
                CameraVector *velocity = reinterpret_cast<CameraVector *>(&item->velocity);
                D3DXVec3Normalize(velocity, &direction);
                item->velocity.x = acceleration * item->velocity.x;
                item->velocity.y = item->velocity.y * acceleration;
                item->velocity.z = acceleration * item->velocity.z;
                item->position.x += item->velocity.x;
                item->position.y = item->velocity.y + item->position.y;
                item->position.z = item->velocity.z + item->position.z;
                if (item->acceleration < 8.0f)
                    item->acceleration = static_cast<float>(item->acceleration + static_cast<double>(0.3f));
            }
            float minimumX = static_cast<float>(item->position.x - 0.0);
            float minimumY = static_cast<float>(item->position.y - 0.0);
            float maximumX = static_cast<float>(item->position.x + 0.0);
            float maximumY = static_cast<float>(item->position.y + 0.0);
            BulletRewardCameraView *camera = reinterpret_cast<BulletRewardCameraView *>(g_PlayerSystem);
            if (!(maximumX < camera->minimumX || maximumY < camera->minimumY ||
                minimumX > camera->maximumX || minimumY > camera->maximumY))
            {
                item->active = 0;
                --manager->count;
                ChargeFromReward(manager);
                if (!(g_SceneController->flags & 0x200))
                    PlayPositionedBulletSound(0x26, item->position.x);
                item->pickupEffectId = CreateRewardPickupEffect(g_BulletManager->document,
                    &item->position).value;
                continue;
            }
            ExecuteBulletAnimation(&item->vm);
        }
        AdvanceRewardTimer(&item->time);
    }
    return 1;
}
