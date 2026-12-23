#include "PlayerLifecycle.hpp"
#include "AnimationVmLookup.hpp"
#include "BulletSoundQueue.hpp"
#include "BulletTransform.hpp"
#include "SceneLifecycle.hpp"
#include "StageTimer.hpp"

static __forceinline void QueueHitSound(int index)
{
    for (int slot = 0; slot < 12; ++slot)
    {
        int sound = g_BulletSoundPlayer.sounds[slot];
        if (sound < 0) g_BulletSoundPlayer.sounds[slot] = index;
        else if (sound != index) continue;
        g_BulletSoundPlayer.counts[slot] = -1;
        break;
    }
}

static __forceinline AnimationVmView *FindHitParticle(AnimationManagerView *manager, AnimationVmId id)
{
    if (!id.value) return 0;
    for (AnimationVmLinkView *link = manager->active; link; link = link->next)
        if (link->vm->id == static_cast<int>(id.value)) return link->vm;
    for (AnimationVmLinkView *link = manager->secondary; link; link = link->next)
        if (link->vm->id == static_cast<int>(id.value)) return link->vm;
    return 0;
}

void __stdcall BeginPlayerHit(PlayerSystemView *player)
{
    player->state = 2;
    CameraVector position;
    position.x = static_cast<float>(player->position.x + 128.0 + 192.0);
    position.y = static_cast<float>(player->position.y + 16.0);
    position.z = player->position.z;
    AnimationVmId id = CreateDocumentAnimation(g_BulletManager->document, 0x51, 0, 0, 0);
    AnimationVmView *vm = FindAnimationVm(g_AnimationManager, id);
    if (vm) reinterpret_cast<CreatedAnimationVmView *>(vm)->position = position;
    for (int i = 0; i < 32; ++i)
    {
        id = CreateDocumentAnimation(g_BulletManager->document, 0x52, 0, 0, 0);
        vm = FindHitParticle(g_AnimationManager, id);
        if (vm) reinterpret_cast<CreatedAnimationVmView *>(vm)->position = position;
    }

    StageTimerView &timer = player->timer1;
    if (!(timer.flags & 1))
    {
        timer.fraction = 0.0f;
        timer.current = 0;
        timer.previous = -999999;
        timer.scale = &g_AnimationTimeScale;
        timer.flags |= 1;
    }
    timer.fraction = 0.0f;
    timer.current = 0;
    timer.previous = -1;

    if (!(g_SceneController->flags & 0x200)) g_BulletSoundPlayer.Play(2);
    QueueHitSound(0x42);
    QueueHitSound(0x3d);
    g_AnimationTimeScale = 0.5f;
}
