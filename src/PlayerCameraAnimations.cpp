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

// The four percent-gauge VMs live inside the camera; address each at use.
static __forceinline CreatedAnimationVmView *CameraDigit(PlayerCameraUpdateView *camera, int index)
{
    return reinterpret_cast<CreatedAnimationVmView *>(camera->animations[index]);
}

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
    CameraVector position;
    position.x = static_cast<float>(camera->center.x + 128.0 + 192.0);
    position.y = static_cast<float>(camera->center.y + 16.0);
    position.z = camera->center.z;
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

    CameraDigit(camera, 0)->origin = position;
    CameraDigit(camera, 1)->origin = position;
    CameraDigit(camera, 2)->origin = position;
    CameraDigit(camera, 3)->origin = position;
    int percent = static_cast<int>(camera->charge * 100.0);
    int hundreds = percent / 100;
    if (hundreds)
    {
        SelectPlayerCameraSprite(CameraDigit(camera, 0), g_PlayerCameraHud->document, hundreds + 0x13);
        CameraDigit(camera, 0)->flags |= 2;
    }
    else CameraDigit(camera, 0)->flags &= ~2u;
    int tens = percent / 10;
    if (tens)
    {
        SelectPlayerCameraSprite(CameraDigit(camera, 1), g_PlayerCameraHud->document, tens % 10 + 0x13);
        CameraDigit(camera, 1)->flags |= 2;
    }
    else CameraDigit(camera, 1)->flags &= ~2u;
    SelectPlayerCameraSprite(CameraDigit(camera, 2), g_PlayerCameraHud->document, percent % 10 + 0x13);
    CameraDigit(camera, 2)->flags |= 2;
    CameraDigit(camera, 3)->flags |= 2;
    reinterpret_cast<AnimationVmView *>(CameraDigit(camera, 0))->Advance();
    reinterpret_cast<AnimationVmView *>(CameraDigit(camera, 1))->Advance();
    reinterpret_cast<AnimationVmView *>(CameraDigit(camera, 2))->Advance();
    reinterpret_cast<AnimationVmView *>(CameraDigit(camera, 3))->Advance();
}
