#include "PlayerCameraUpdate.hpp"
#include "AnimationVmLookup.hpp"
#include "AnimationVmActions.hpp"

namespace
{
struct CameraAnimationAngleView
{
    unsigned char unknown000[0x2c];
    float angle;
};
struct CameraAnimationHudView
{
    unsigned char unknown000[0xa3ec];
    unsigned int flags;
};

static __forceinline void PositionCameraAnimation(AnimationManagerView *manager,
    AnimationVmId id, const CameraVector &position)
{
    AnimationVmView *found = FindAnimationVm(manager, id);
    if (found)
        reinterpret_cast<CreatedAnimationVmView *>(found)->position = position;
}
}

void __stdcall UpdatePlayerCameraAnimations(PlayerCameraUpdateView *camera)
{
    AnimationManagerView *manager = g_AnimationManager;
    AnimationVmView *vm = FindAnimationVm(manager, camera->animationIds[0]);
    if (vm)
    {
        vm->flags |= 4;
        reinterpret_cast<CameraAnimationAngleView *>(vm)->angle = camera->angle;
    }
    CameraVector position = {
        static_cast<float>(camera->center.x + 128.0 + 192.0),
        static_cast<float>(camera->center.y + 16.0), camera->center.z
    };
    PositionCameraAnimation(manager, camera->animationIds[0], position);
    PositionCameraAnimation(g_AnimationManager, camera->animationIds[1], position);
    PositionCameraAnimation(g_AnimationManager, camera->animationIds[9], position);
    PositionCameraAnimation(g_AnimationManager, camera->animationIds[10], position);
    if (reinterpret_cast<CameraAnimationHudView *>(g_PlayerCameraHud)->flags & 4)
    {
        SetAnimationInterruptById(camera->animationIds[0], 5);
        SetAnimationInterruptById(camera->animationIds[1], 5);
        SetAnimationInterruptById(camera->animationIds[9], 5);
        SetAnimationInterruptById(camera->animationIds[10], 5);
    }

    CreatedAnimationVmView *digit0 = reinterpret_cast<CreatedAnimationVmView *>(camera->animations[0]);
    CreatedAnimationVmView *digit1 = reinterpret_cast<CreatedAnimationVmView *>(camera->animations[1]);
    CreatedAnimationVmView *digit2 = reinterpret_cast<CreatedAnimationVmView *>(camera->animations[2]);
    CreatedAnimationVmView *suffix = reinterpret_cast<CreatedAnimationVmView *>(camera->animations[3]);
    digit0->origin = position;
    digit1->origin = position;
    digit2->origin = position;
    suffix->origin = position;
    int percent = static_cast<int>(camera->charge * 100.0);
    int hundreds = percent / 100;
    if (hundreds)
    {
        SelectPlayerCameraSprite(digit0, g_PlayerCameraHud->document, hundreds + 0x13);
        digit0->flags |= 2;
    }
    else digit0->flags &= ~2u;
    int tens = percent / 10;
    if (tens)
    {
        SelectPlayerCameraSprite(digit1, g_PlayerCameraHud->document, tens % 10 + 0x13);
        digit1->flags |= 2;
    }
    else digit1->flags &= ~2u;
    SelectPlayerCameraSprite(digit2, g_PlayerCameraHud->document, percent % 10 + 0x13);
    digit2->flags |= 2;
    suffix->flags |= 2;
    reinterpret_cast<AnimationVmView *>(digit0)->Advance();
    reinterpret_cast<AnimationVmView *>(digit1)->Advance();
    reinterpret_cast<AnimationVmView *>(digit2)->Advance();
    reinterpret_cast<AnimationVmView *>(suffix)->Advance();
}
