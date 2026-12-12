#include "PlayerCameraInitialize.hpp"
#include "PlayerCameraUpdate.hpp"
#include "BestShotData.hpp"
#include "GameState.hpp"
#include "AngleMath.hpp"
#include <string.h>

namespace
{
struct CameraFrameParameters
{
    float fullWidth, fullHeight, minimumWidth, minimumHeight;
    int successfulShots, totalShots, shotLimit, blocked;
};

struct CameraDigitTextView
{
    unsigned char unknown000[0x4a4];
    unsigned char height, width;
};

struct SceneCameraLimitsView
{
    unsigned char unknown000[0x21];
    signed char shotLimit[2];
};

typedef char CameraFrameParametersSize[(sizeof(CameraFrameParameters) == 0x20) ? 1 : -1];
typedef char CameraFrameLimitOffset[(offsetof(CameraFrameParameters, shotLimit) == 0x18) ? 1 : -1];

__forceinline void ResetCameraTimer(StageTimerView &timer)
{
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
}

__forceinline void InitializeCameraDigit(CreatedAnimationVmView *vm)
{
    AnimationDocumentView *document = g_PlayerCameraHud->document;
    ResetCreatedAnimationVm(vm);
    CameraDigitTextView *text = reinterpret_cast<CameraDigitTextView *>(vm);
    text->width = 16;
    text->height = 16;
    InitializeDocumentAnimation(vm, document, 0x25);
}
}

// Set up the viewfinder and its four embedded charge-gauge VMs at scene entry.
// The original scene definition provides a signed per-character shot limit.
void __stdcall InitializePlayerCamera(PlayerCameraUpdateView *camera)
{
    memset(camera, 0, sizeof(*camera));
    ResetCameraTimer(camera->stateTime);
    ResetCameraTimer(camera->time1364);
    camera->unknown13c4 = 0;
    ResetCameraTimer(camera->readyTime);

    camera->animationIds[1] = SpawnDocumentAnimation(g_PlayerCameraHud->document, 0x18, 0, 0, 0);
    camera->center = g_PlayerSystem->position;
    camera->center.x = 0.0f;
    camera->center.y = 400.0f;
    if (g_SelectedScene->index == 0)
        camera->charge = 0.9f;
    else
        camera->charge = 0.5f;
    camera->radius = 56.0f;
    CameraFrameParameters *frame = reinterpret_cast<CameraFrameParameters *>(camera->unknown13a0);
    frame->shotLimit = 0;
    camera->flags = (camera->flags & ~8u) | 0x10;
    camera->shutterArmed = 1;

    CreatedAnimationVmView *digit0 = reinterpret_cast<CreatedAnimationVmView *>(camera->animations[0]);
    CreatedAnimationVmView *digit1 = reinterpret_cast<CreatedAnimationVmView *>(camera->animations[1]);
    CreatedAnimationVmView *digit2 = reinterpret_cast<CreatedAnimationVmView *>(camera->animations[2]);
    CreatedAnimationVmView *percent = reinterpret_cast<CreatedAnimationVmView *>(camera->animations[3]);
    InitializeCameraDigit(digit0);
    InitializeCameraDigit(digit1);
    InitializeCameraDigit(digit2);
    InitializeCameraDigit(percent);
    SelectPlayerCameraSprite(digit0, g_PlayerCameraHud->document, 0x14);
    SelectPlayerCameraSprite(digit1, g_PlayerCameraHud->document, 0x13);
    SelectPlayerCameraSprite(digit2, g_PlayerCameraHud->document, 0x13);
    SelectPlayerCameraSprite(percent, g_PlayerCameraHud->document, 0x1d);

    digit0->position.x = -36.0f;
    digit0->position.y = -12.0f;
    digit0->position.z = 0.0f;
    digit1->position.x = -27.0f;
    digit1->position.y = -12.0f;
    digit1->position.z = 0.0f;
    digit2->position.x = -18.0f;
    digit2->position.y = -12.0f;
    digit2->position.z = 0.0f;
    percent->position.x = -9.0f;
    percent->position.y = -12.0f;
    percent->position.z = 0.0f;

    const SceneCameraLimitsView *limits = reinterpret_cast<const SceneCameraLimitsView *>(g_SelectedScene);
    frame->shotLimit = limits->shotLimit[g_GameState.playerCharacter];
    camera->heading = -1.5707964f;
    camera->angle = NormalizeAngle(camera->heading);
    camera->angleOffset = NormalizeAngle(0.0f);
    camera->flags &= ~0x80u;
    camera->shotCount = 0;

    if (g_GameState.playerCharacter == 0)
    {
        frame->fullWidth = 192.0f;
        frame->fullHeight = 256.0f;
        frame->minimumWidth = 48.0f;
        frame->minimumHeight = 64.0f;
        camera->animationIds[0] = SpawnDocumentAnimation(g_PlayerCameraHud->document, 0x16, 0, 0, 0);
    }
    else
    {
        frame->fullWidth = 256.0f;
        frame->fullHeight = 144.0f;
        frame->minimumWidth = 230.0f;
        frame->minimumHeight = 130.0f;
        camera->animationIds[0] = SpawnDocumentAnimation(g_PlayerCameraHud->document, 0x17, 0, 0, 0);
    }
}

// The stage-script command enables all player callbacks before initializing
// the camera subobject, not the entire player allocation.
void EnablePlayerCameraForScene()
{
    PlayerSystemView *player = g_PlayerSystem;
    player->tickTask->flags.value |= 2;
    player->drawTask->flags.value |= 2;
    player->extraDrawTask->flags.value |= 2;
    InitializePlayerCamera(reinterpret_cast<PlayerCameraUpdateView *>(&player->effects));
}
