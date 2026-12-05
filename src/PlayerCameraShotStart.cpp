#include "PlayerCameraUpdate.hpp"
#include "AnimationVmRetire.hpp"
#include "BulletSoundQueue.hpp"
#include "AnimationVmLookup.hpp"
#include "AnimationVmActions.hpp"

void SignalPlayerCameraHud();

void __stdcall BeginPlayerCameraShot(PlayerCameraUpdateView *camera)
{
    if (camera->state != 0) return;
    camera->state = 1;
    if (!(camera->stateTime.flags & 1))
    {
        camera->stateTime.flags |= 1;
        camera->stateTime.fraction = 0.0f;
        camera->stateTime.current = 0;
        camera->stateTime.previous = -999999;
        camera->stateTime.scale = &g_AnimationTimeScale;
    }
    camera->stateTime.fraction = 0.0f;
    camera->stateTime.current = 0;
    camera->stateTime.previous = -1;
    camera->flags &= ~0x40u;

    camera->animationIds[2] = CreateDocumentAnimation(g_PlayerCameraHud->document, 0x19, 0, 0, 0).value;
    camera->animationIds[3] = CreateDocumentAnimation(g_PlayerCameraHud->document, 0x1a, 0, 0, 0).value;
    camera->animationIds[4] = CreateDocumentAnimation(g_PlayerCameraHud->document, 0x1b, 0, 0, 0).value;
    camera->animationIds[5] = CreateDocumentAnimation(g_PlayerCameraHud->document, 0x1c, 0, 0, 0).value;
    camera->animationIds[6] = CreateDocumentAnimation(g_PlayerCameraHud->document, 0x1d, 0, 0, 0).value;

    AnimationManagerView *manager = g_AnimationManager;
    if (FindAnimationVm(manager, camera->animationIds[9])) RetireAnimationVmById(camera->animationIds[9]);
    camera->animationIds[9] = 0;
    if (FindAnimationVm(manager, camera->animationIds[10])) RetireAnimationVmById(camera->animationIds[10]);
    camera->animationIds[10] = 0;
    if (!(g_SceneController->flags & 0x200)) g_BulletSoundPlayer.Play(0x3d);
    SignalPlayerCameraHud();
}
