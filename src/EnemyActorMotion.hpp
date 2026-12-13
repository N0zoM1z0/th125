#pragma once
#include "PhotoEnemyState.hpp"
#include "EnemyActorTween.hpp"
#include "StageTween.hpp"
#include "AnimationCreation.hpp"
#include "BulletTransform.hpp"

struct StageSceneMesh;

namespace EnemyPhoto
{
struct ActorPose
{
    CameraVector position, velocity;
    float speed, angle, distance, radialSpeed, tilt, stretch;
    unsigned int flags;

    void AdvanceVelocity();
    void Integrate();
};
typedef int (__fastcall *ActorCallback)(PhotoEnemyMovement *);

struct PhotoEnemyMovement
{
    ActorPose previous, world, base, offset;
    float photoWidth, photoHeight;
    float contactWidth, contactHeight;
    AnimationVmId attachments[16];
    CameraVector attachmentOffsets[14];
    unsigned char unknown1c8[0x1e0 - 0x1c8];
    int attachmentParents[14];
    unsigned char unknown218[8];
    int attachmentDocument, mainAnimationDocument, mainAnimationScript;
    int motionScriptBase, motionDirection;
    int scriptValue234, scriptValue238;
    unsigned int spawnArguments[12];
    StageTimerView scriptTime, localTime;
    unsigned char unknown294[0x2a0 - 0x294];
    StageVectorTween basePosition, offsetPosition;
    ActorPairTween baseAngleSpeed, offsetAngleSpeed, baseDistance, offsetDistance;
    ActorPairTween baseAxisStretch, offsetAxisStretch;
    BulletSpawnPattern bulletPatterns[16];
    BulletVectorView bulletOffsets[16], bulletOrigins[16];
    float visibleWidth, visibleHeight;
    float clampX, clampY, clampWidth, clampHeight;
    unsigned char unknown2778[4];
    int shotLimit, shotCounter, shotsRemaining, shotFrameLimit;
    unsigned char unknown278c[4];
    unsigned int secondaryFlags;
    ShotRewardBurst shotRewards;
    int captureSound, captureAnimation, captureDocument;
    unsigned char unknown27b4[8];
    int scriptValue27bc;
    StageTimerView contactTimer, contactCooldown;
    AnimationVmId statusEffect;
    StageTimerView statusTime;
    int statusDuration;
    unsigned int flags;
    int motionLimit, savedMotionScript, bossSlot;
    float spawnExclusionDistanceSquared;
    unsigned char unknown2818[0x2898 - 0x2818];
    PhotoEnemy *actor;
    StageSceneMesh *lensMesh;
    float lensRadiusTarget, lensRadius;
    unsigned int lensColor;
    float lensPhaseX, lensPhaseY;
    const char *namedCallback;
    int callbackParameter;
    ActorCallback update;
    unsigned char unknown28c0[8];
    ActorCallback contact;

    SecondaryVm *CurrentScript() const { return actor->current; }
    int ReadScriptInt(int slot) const;
    float ReadScriptFloat(int slot) const;
    int *ScriptIntDestination() const;
    float *ScriptFloatDestination(int slot) const;
    int ReadPackedScriptInt(int slot, int value) const;
    float ReadPackedScriptFloat(int slot, float value) const;
    void ComposePosition();
    int DispatchHighScript();
};

typedef char ActorPoseLayout[(sizeof(ActorPose) == 0x34 && offsetof(ActorPose, flags) == 0x30) ? 1 : -1];
typedef char ActorMotionLayout[(offsetof(PhotoEnemyMovement, world) == 0x34 &&
    offsetof(PhotoEnemyMovement, attachments) == 0xe0 && offsetof(PhotoEnemyMovement, attachmentDocument) == 0x220 &&
    offsetof(PhotoEnemyMovement, spawnArguments) == 0x23c && offsetof(PhotoEnemyMovement, basePosition) == 0x2a0 &&
    offsetof(PhotoEnemyMovement, baseAxisStretch) == 0x428 && offsetof(PhotoEnemyMovement, offsetAxisStretch) == 0x464 &&
    offsetof(PhotoEnemyMovement, bulletPatterns) == 0x4a0 && offsetof(PhotoEnemyMovement, bulletOffsets) == 0x25e0 &&
    offsetof(PhotoEnemyMovement, bulletOrigins) == 0x26a0 && offsetof(PhotoEnemyMovement, visibleWidth) == 0x2760 &&
    offsetof(PhotoEnemyMovement, shotRewards) == 0x2794 && offsetof(PhotoEnemyMovement, captureAnimation) == 0x27ac &&
    offsetof(PhotoEnemyMovement, flags) == 0x2804 &&
    offsetof(PhotoEnemyMovement, actor) == 0x2898 && offsetof(PhotoEnemyMovement, contact) == 0x28c8) ? 1 : -1];
}
