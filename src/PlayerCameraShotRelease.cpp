#include "PlayerCameraShotResult.hpp"
#include "AnimationVmRetire.hpp"
#include "AngleMath.hpp"
#include "BulletCancel.hpp"
#include "GameState.hpp"
#include <math.h>
#include <string.h>
#include "AnimationVmActions.hpp"

namespace
{
struct CameraShotCountersView
{
    unsigned char unknown000[0x13b0];
    int index, total, limit, blocked;
};
typedef char CameraShotBlockedOffset[(offsetof(CameraShotCountersView,blocked)==0x13bc)?1:-1];

inline void ResetShotTimer(StageTimerView *timer)
{
    if (!(timer->flags & 1))
    {
        timer->fraction = 0.0f;
        timer->current = 0;
        timer->previous = -999999;
        timer->scale = &g_AnimationTimeScale;
        timer->flags |= 1;
    }
    timer->fraction = 0.0f;
    timer->current = 0;
    timer->previous = -1;
}

inline void RetireCameraFrame(PlayerCameraUpdateView *camera)
{
    RetireAnimationVmById(camera->animationIds[2]);
    RetireAnimationVmById(camera->animationIds[3]);
    RetireAnimationVmById(camera->animationIds[4]);
    RetireAnimationVmById(camera->animationIds[5]);
    RetireAnimationVmById(camera->animationIds[6]);
}
}

unsigned int __stdcall ReleasePlayerCamera(PlayerCameraUpdateView *camera)
{
    RetireCameraFrame(camera);
    PlayerCameraShotSummary summary;
    const CameraVector *position = &g_PlayerSystem->position;
    int nearby = CountNearbyBulletPoints(reinterpret_cast<const BulletVectorView *>(position), 22.0f);
    summary.nearbyPoints = nearby + CountNearbyPlayerCameraLaserPoints(position, 22.0f);

    const float pi = 3.1415927410125732f;
    const float halfPi = 1.5707963705062866f;
    const double tolerance = static_cast<double>(0.03f);
    float snap;
    if (fabsf(NormalizeAngle(PlayerCameraAngleDifference(camera->angle, pi))) < tolerance)
        snap = pi;
    else if (fabsf(NormalizeAngle(static_cast<float>(camera->angle + static_cast<double>(pi)))) < tolerance)
        snap = pi;
    else if (fabsf(NormalizeAngle(PlayerCameraAngleDifference(camera->angle, halfPi))) < tolerance)
        snap = halfPi;
    else if (tolerance > fabsf(NormalizeAngle(static_cast<float>(camera->angle + static_cast<double>(halfPi)))))
        snap = -halfPi;
    else if (fabsf(camera->angle) < tolerance)
        snap = 0.0f;
    else goto captured;
    camera->angle = NormalizeAngle(snap);

captured:
    CameraShotCountersView *shots = reinterpret_cast<CameraShotCountersView *>(camera);
    const float captureAngle = camera->angle;
    shots->blocked = 0;
    int lasers = CapturePlayerCameraLasers(&camera->center, &camera->extent, captureAngle, &shots->blocked);
    int enemies = CapturePlayerCameraEnemies(&camera->center, &camera->extent, captureAngle, &shots->blocked);
    BulletTransformView *bullets = SelectCapturedBullets(
        reinterpret_cast<const BulletVectorView *>(&camera->center),
        reinterpret_cast<const BulletVectorView *>(&camera->extent), captureAngle);
    SummarizePlayerCameraShot(camera, bullets, enemies, lasers, &summary);
    if (camera->flags & 1)
    {
        SubmitPlayerCameraPhoto(&camera->center, shots->index,
            static_cast<int>(camera->extent.x), static_cast<int>(camera->extent.y),
            camera->angle, summary.score, &summary, 1);
        ++shots->index;
    }
    else
        SubmitPlayerCameraPhoto(&camera->center, 10,
            static_cast<int>(camera->extent.x), static_cast<int>(camera->extent.y),
            camera->angle, summary.score, &summary, 1);
    ++shots->total;
    camera->charge = static_cast<float>(camera->charge - (g_GameState.playerCharacter ? 0.5 : 1.0));
    if (camera->charge <= 0.0f) camera->charge = 0.0f;
    if (shots->index < shots->limit)
        camera->state = 2;
    else
    {
        camera->charge = 0.0f;
        camera->state = 4;
        g_PlayerSystem->state = 3;
        ResetShotTimer(&g_PlayerSystem->timer1);
    }
    g_AnimationTimeScale = 1.0f;
    ResetShotTimer(&camera->stateTime);
    StopPlayerCameraSound(0x3d);
    if (!(g_SceneController->flags & 0x200)) g_BulletSoundPlayer.Play(0x3c);
    return camera->flags & 1;
}

void __stdcall ExhaustPlayerCamera(PlayerCameraUpdateView *camera)
{
    RetireCameraFrame(camera);
    PlayerCameraShotSummary summary;
    memset(&summary, 0, sizeof(summary));
    SubmitPlayerCameraPhoto(&camera->center, 10, 64, 48, camera->angle, 0, &summary, 0);
    camera->charge = 0.5f;
    g_AnimationTimeScale = 1.0f;
    ResetShotTimer(&camera->stateTime);
    camera->flags &= ~1u;
    camera->state = 2;
    g_AnimationTimeScale = 1.0f;
    ResetShotTimer(&camera->stateTime);
    StopPlayerCameraSound(0x3d);
}
