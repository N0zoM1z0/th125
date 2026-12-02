#include "BulletReward.hpp"
#include "Random.hpp"

static __forceinline void ResetRewardTimer(StageTimerView *time)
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

// This text byte pair is outside the general creation view's named fields.
struct BulletRewardTextView
{
    unsigned char unknown000[0x4a4];
    unsigned char textHeight, unknown4a5;
};

int __stdcall SpawnBulletReward(const BulletVectorView *position, int color)
{
    BulletRewardManagerView *manager = g_BulletRewardManager;
    BulletRewardView *item = &manager->items[manager->cursor];
    if (manager->count >= 200) return 0;
    int scanned = 0;
    while (item->active)
    {
        ++manager->cursor;
        if (manager->cursor >= 200)
        {
            manager->cursor = 0;
            item = manager->items;
        }
        ++scanned;
        ++item;
        if (scanned >= 200) return 0;
    }
    item->active = 1;
    item->position = *position;
    item->velocity.z = 0.0f;
    float magnitude = static_cast<float>(static_cast<float>(NextRandom32(&g_TextRandomState)) * 2.3283064365386963e-10);
    magnitude = static_cast<float>(magnitude * 3.0);
    magnitude = static_cast<float>(magnitude + 1.0);
    float angle = static_cast<float>(static_cast<float>(NextRandom32(&g_TextRandomState)) * 4.656612873077393e-10 - 1.0);
    angle = static_cast<float>(angle * static_cast<double>(3.1415927f));
    item->velocity.FromAngleMagnitude(angle, magnitude);
    ResetRewardTimer(&item->time);
    item->acceleration = 0.0f;
    AnimationDocumentView *document = g_BulletManager->document;
    ResetCreatedAnimationVm(&item->vm);
    BulletRewardTextView *text = reinterpret_cast<BulletRewardTextView *>(&item->vm);
    text->unknown4a5 = 16;
    text->textHeight = 16;
    InitializeDocumentAnimation(&item->vm, document, 0x4f);
    item->vm.default3c4 = color;
    ++manager->count;
    return 0;
}
