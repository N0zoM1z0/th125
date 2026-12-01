#include "PlayerResources.hpp"
#include "AnimationVmRetire.hpp"

static inline void AssignPlayerTimer(StageTimerView *time, int frame)
{
    if (!(time->flags & 1))
    {
        time->fraction = 0.0f;
        time->current = 0;
        time->previous = -999999;
        time->scale = &g_AnimationTimeScale;
        time->flags |= 1;
    }
    time->current = frame;
    time->previous = static_cast<int>(static_cast<unsigned int>(frame) - 1);
    time->fraction = static_cast<float>(frame);
}

static inline AnimationVmView *FindPlayerEffect(unsigned int id)
{
    if (!id) return 0;
    for (AnimationVmLinkView *link = g_AnimationManager->active; link; link = link->next)
        if (static_cast<unsigned int>(link->vm->id) == id) return link->vm;
    for (AnimationVmLinkView *link = g_AnimationManager->secondary; link; link = link->next)
        if (static_cast<unsigned int>(link->vm->id) == id) return link->vm;
    return 0;
}

struct PlayerAnimationTextView
{
    unsigned char unknown000[0x4a4];
    unsigned char textHeight, textWidth;
};

void __stdcall ResetPlayerState(PlayerSystemView *player)
{
    player->state = 1;
    AssignPlayerTimer(&player->timer0, -1);
    AssignPlayerTimer(&player->timer1, 0);
    RetireAnimationVm(player->animationId);
    player->animationId = 0;
    player->effectScale = 1.0f;
    PlayerEffectsView *effects = &player->effects;
    for (int i = 0; i < 9; ++i)
    {
        MarkAnimationVmRetired(FindPlayerEffect(effects->animationIds[i]));
        effects->animationIds[i] = 0;
    }
    MarkAnimationVmRetired(FindPlayerEffect(effects->animationId40));
    effects->animationId40 = 0;
    MarkAnimationVmRetired(FindPlayerEffect(effects->animationId44));
    effects->animationId44 = 0;
    ResetCreatedAnimationVm(&player->vm);
    PlayerAnimationTextView *text = reinterpret_cast<PlayerAnimationTextView *>(&player->vm);
    text->textHeight = text->textWidth = 16;
    InitializeDocumentAnimation(&player->vm, player->document, 0);
    player->position.x = 0.0f;
    player->position.y = 400.0f;
    player->fixedX = 0;
    player->fixedY = 51200;
    PlayerDataHeaderView *data = reinterpret_cast<PlayerDataHeaderView *>(player->playerData);
    player->axisSpeedX = static_cast<int>(data->axisX * 128.0);
    player->axisSpeedY = static_cast<int>(data->axisY * 128.0);
    player->diagonalSpeedX = static_cast<int>(data->diagonalX * 128.0);
    player->diagonalSpeedY = static_cast<int>(data->diagonalY * 128.0);
    AssignPlayerTimer(&player->timer0, -1);
    data = reinterpret_cast<PlayerDataHeaderView *>(player->playerData);
    float extent = static_cast<float>(data->extent0 * 0.5);
    player->collisionExtents[0].x = player->collisionExtents[0].y = extent;
    player->collisionExtents[0].z = 5.0f;
    extent = static_cast<float>(data->extent1 * 0.5);
    player->collisionExtents[1].x = player->collisionExtents[1].y = extent;
    player->collisionExtents[1].z = 5.0f;
    extent = static_cast<float>(data->extent2 * 0.5);
    player->collisionExtents[2].x = player->collisionExtents[2].y = extent;
    player->collisionExtents[2].z = 5.0f;
}
