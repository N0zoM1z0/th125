#pragma once
#include "AnimationCreation.hpp"
#include "PlayerLifecycle.hpp"
#include "SceneLifecycle.hpp"
#include "AnimationRuntime.hpp"
#include "AnimationSpriteSelect.hpp"
#include "StageScript.hpp"

// Camera subobject rooted at player +0x2484. A storage view only: creating
// this view must not impose a new construction policy on the player's VMs.
struct BulletTransformView;
struct PlayerCameraShotSummary;

struct PlayerCameraUpdateView
{
    int state;
    CameraVector position, offset;
    AnimationVmId animationIds[11];
    unsigned char animations[4][0x4bc];
    float radius, heading;
    CameraVector previousPlayerPosition;
    float charge;
    StageTimerView stateTime, time1364, readyTime, time138c;
    unsigned char unknown13a0[0x20];
    unsigned int flags;
    int unknown13c4, shotCount;
    CameraVector center, extent;
    float angle, previousAngle, angleOffset;
    int shutterArmed;

    // Scores a released shot: captured bullets, enemies and lasers (TH095's
    // CalculatePhotoScore member, called with the camera as this).
    int SummarizeShot(BulletTransformView *bullets, PlayerCameraShotSummary *summary,
        int enemies, int lasers);
};
struct PlayerCameraInputView { unsigned int current, previous, repeat, pressed; };
struct PlayerCameraEnemyView { unsigned char unknown000[0x11f4]; CameraVector position; };
struct PlayerCameraEnemyManagerView { unsigned char unknown000[0x54]; PlayerCameraEnemyView *target; };
struct PlayerCameraHudView { unsigned char unknown000[0xa3e4]; AnimationDocumentView *document; };
extern PlayerCameraInputView g_PlayerCameraInput;
extern PlayerCameraEnemyManagerView *g_PlayerCameraEnemies;
extern PlayerCameraHudView *g_PlayerCameraHud;

void __stdcall UpdatePlayerCamera(PlayerCameraUpdateView *camera);
float __stdcall PlayerCameraAbsolute(float value);
float __fastcall PlayerCameraAngleToPlayer(const CameraVector *position);
float __fastcall PlayerCameraAngleTowardPlayer(const CameraVector *position);
float __stdcall PlayerCameraVectorAngle(const CameraVector *vector);
float __stdcall PlayerCameraDistance(const CameraVector *a, const CameraVector *b);
void __stdcall PlayerCameraVectorLength(CameraVector *out, const CameraVector *vector, float magnitude);
void __stdcall MovePlayerCamera(PlayerCameraUpdateView *camera);
unsigned int __stdcall ReleasePlayerCamera(PlayerCameraUpdateView *camera);
void __stdcall ExhaustPlayerCamera(PlayerCameraUpdateView *camera);
void __stdcall ChargePlayerCamera(PlayerCameraUpdateView *camera);
void __stdcall BeginPlayerCameraShot(PlayerCameraUpdateView *camera);
void __stdcall UpdatePlayerCameraAnimations(PlayerCameraUpdateView *camera);
int __stdcall PlayerCameraHasTarget(PlayerCameraUpdateView *camera,
    float *distance, float *health, CameraVector *position, CameraVector *size);
unsigned int PlayerCameraInputDirection();
void __stdcall StopPlayerCameraSound(int index);
void __stdcall ResetPlayerCameraAnimation(CreatedAnimationVmView *vm, AnimationDocumentView *document, int script);
int __stdcall HasPlayerCameraAnimation(AnimationVmId *id);
void __stdcall PositionPlayerCameraAnimation(unsigned int id, const CameraVector *position);
CameraVector *__stdcall PlayerCameraScreenPosition(CameraVector *out, const CameraVector *in);

typedef char PlayerCameraUpdateSize[(sizeof(PlayerCameraUpdateView)==0x13f4)?1:-1];
typedef char PlayerCameraUpdateRadius[(offsetof(PlayerCameraUpdateView,radius)==0x1338)?1:-1];
typedef char PlayerCameraUpdateCharge[(offsetof(PlayerCameraUpdateView,charge)==0x134c)?1:-1];
typedef char PlayerCameraUpdateReadyTime[(offsetof(PlayerCameraUpdateView,readyTime)==0x1378)?1:-1];
typedef char PlayerCameraUpdateFlags[(offsetof(PlayerCameraUpdateView,flags)==0x13c0)?1:-1];
typedef char PlayerCameraUpdateCenter[(offsetof(PlayerCameraUpdateView,center)==0x13cc)?1:-1];
typedef char PlayerCameraUpdateAngle[(offsetof(PlayerCameraUpdateView,angle)==0x13e4)?1:-1];
