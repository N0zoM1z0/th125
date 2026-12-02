#pragma once
#include "StageTimer.hpp"
#include "BulletSoundQueue.hpp"
#include <stddef.h>

struct CreatedAnimationVmView;
struct AnimationDocumentView;
struct AnimationSpriteView;
struct BulletTransformView;
struct BulletVectorView
{
    float x, y, z;
    void FromAngleMagnitude(float angle, float magnitude);
};

// TH125 records are payload first, then kind and scheduling control.
struct BulletTransformRecord
{
    float value0, value1;
    int argument0, argument1;
    unsigned int kind;
    int allowWhileActive;
};

struct BulletSpriteMetadata
{
    int script;
    unsigned char unknown004[0x104 - 4];
    float radius;
    unsigned char unknown108[4];
    unsigned int despawnMode;
    unsigned char unknown110[4];
};

struct BulletSpawnPattern
{
    unsigned short type;
    short color;
    BulletVectorView position;
    float angle, angleStep, speed1, speed2;
    float spawnRadius;
    BulletTransformRecord transforms[18];
    unsigned int unknown1d4[9];
    short count1, count2;
    unsigned short aimMode, unknown1fe;
    unsigned int flags;
    int spawnSound, transformSound, transformStartIndex;
    unsigned int unknown210;
    BulletSpawnPattern();
};

struct BulletVectorTween
{
    BulletVectorView initial, target, control1, control2;
    StageTimerView time;
    int duration, mode;
};
struct BulletScalarTween
{
    float initial, target, control1, control2;
    StageTimerView time;
    int duration, mode;
    void ResetTime();
};

// Partial view of the real bullet, not a TH095 VM or timer layout.
struct BulletTransformView
{
    unsigned int flags;
    int offscreenCullDelay;
    unsigned char vmPrefix[0x3fc];
    AnimationSpriteView *sprite;
    unsigned int unknown408;
    int animationActivated;
    unsigned char unknown410[0x48c - 0x410];
    unsigned int vmFlags;
    unsigned int vmFlags2;
    unsigned char unknown494[0x4bc - 0x494];
    void (__fastcall *vmCallback)(CreatedAnimationVmView *);
    BulletTransformView *vmCallbackOwner;
    BulletVectorView position, velocity;
    float speed, angle, radius, radiusCopy;
    int ownerTag;
    unsigned char unknown4f0[0x500 - 0x4f0];
    int collisionDelay;
    int despawnScript;
    unsigned int activeFlags;
    unsigned int initialTransformFlags;
    unsigned short unknown510;
    short state;
    unsigned int unknown514;
    BulletTransformView *nextDraw;
    int spawnReset51c;
    int transformSound, transformIndex;
    int drawBucketIndex;
    BulletTransformRecord transforms[18];
    StageTimerView decelerationTime;
    unsigned char unknown6f0[0x700 - 0x6f0];
    float decelerationZ;
    unsigned char unknown704[0x710 - 0x704];
    StageTimerView vectorTime;
    float vectorMagnitude, vectorAngle;
    BulletVectorView vectorAcceleration;
    int vectorDuration;
    unsigned char unknown73c[8];
    StageTimerView polarTime;
    float speedDelta, angleDelta;
    unsigned char unknown760[12];
    int polarDuration;
    unsigned char unknown770[8];
    StageTimerView directionTime;
    float directionSpeed, directionAngle;
    unsigned char unknown794[12];
    int directionInterval, directionRepeat, directionCompleted;
    unsigned char unknown7ac[0x7c0 - 0x7ac];
    float bounceSpeed;
    unsigned char unknown7c4[16];
    int bouncesCompleted, bounceLimit, bounceFlags;
    StageTimerView waitTime;
    unsigned char unknown7f4[0x814 - 0x7f4];
    StageTimerView wrapTime0;
    unsigned char unknown828[0x848 - 0x828];
    StageTimerView wrapTime1;
    unsigned char unknown85c[0x8b0 - 0x85c];
    StageTimerView moveTime;
    float moveInitialSpeed;
    unsigned char unknown8c8[4];
    BulletVectorView moveTarget;
    int moveDuration, moveMode;
    unsigned char unknown8e0[4];
    StageTimerView angleSpeedTime;
    float angleSpeedMagnitude, angleSpeedAngle;
    BulletVectorView angleSpeedVector;
    int angleSpeedDuration;
    unsigned char unknown910[8];
    StageTimerView changeTime;
    float changeMagnitude, changeAngle;
    BulletVectorView changeVector;
    int changeDuration;
    unsigned char unknown944[8];
    StageTimerView specialTime;
    unsigned char unknown960[0x974 - 0x960];
    int specialArgument;
    unsigned char unknown978[12];
    BulletVectorTween positionTween;
    BulletScalarTween scalarTween;
    float scale;
    StageTimerView despawnTime, lifetime;
    BulletSpriteMetadata *spriteMetadata;
    short type, color;
    BulletTransformView *nextCaptured;

    void AdvanceTransformProgram();
};

// Provisional owner views for dependencies not yet reconstructed.
struct BulletManagerTransformView
{
    unsigned char unknown000[0x10];
    BulletTransformView *bulletCursor;
    BulletTransformView *drawHeads[6], *drawTails[6];
    BulletVectorView capturePosition, captureSize;
    int activeBulletCount;
    float spawnExclusionDistanceSquared;
    BulletTransformView bullets[2001];
    AnimationDocumentView *document;
};
extern BulletManagerTransformView *g_BulletManager;
extern BulletSpriteMetadata g_BulletSprites[];
extern int g_BulletDespawnScripts[];
extern BulletVectorView g_BulletTweenZero;

float __fastcall AimBulletAtPlayer(const BulletVectorView *position);
void __stdcall InitializeBulletAnimation(CreatedAnimationVmView *vm,
    AnimationDocumentView *document, int script);
int __stdcall BeginBulletDespawn(BulletTransformView *bullet);
void __stdcall InterruptBulletAnimation(CreatedAnimationVmView *vm);
void __fastcall SynchronizeBulletAnimation(CreatedAnimationVmView *vm);
int __stdcall SpawnBulletPattern(BulletSpawnPattern *pattern);

typedef char BulletTransformRecordSize[(sizeof(BulletTransformRecord) == 24) ? 1 : -1];
typedef char BulletSpriteMetadataSize[(sizeof(BulletSpriteMetadata) == 0x114) ? 1 : -1];
typedef char BulletSpawnPatternSize[(sizeof(BulletSpawnPattern) == 0x214) ? 1 : -1];
typedef char BulletSpawnRecordsOffset[(offsetof(BulletSpawnPattern, transforms) == 0x24) ? 1 : -1];
typedef char BulletVmOffset[(offsetof(BulletTransformView, vmPrefix) == 8) ? 1 : -1];
typedef char BulletTransformIndexOffset[(offsetof(BulletTransformView, transformIndex) == 0x524) ? 1 : -1];
typedef char BulletTransformRecordsOffset[(offsetof(BulletTransformView, transforms) == 0x52c) ? 1 : -1];
typedef char BulletVectorTimeOffset[(offsetof(BulletTransformView, vectorTime) == 0x710) ? 1 : -1];
typedef char BulletMoveTimeOffset[(offsetof(BulletTransformView, moveTime) == 0x8b0) ? 1 : -1];
typedef char BulletPositionTweenOffset[(offsetof(BulletTransformView, positionTween) == 0x984) ? 1 : -1];
typedef char BulletScalarTweenOffset[(offsetof(BulletTransformView, scalarTween) == 0x9d0) ? 1 : -1];
typedef char BulletTypeOffset[(offsetof(BulletTransformView, type) == 0xa2c) ? 1 : -1];

typedef char BulletSpriteOffset[(offsetof(BulletTransformView, sprite) == 0x404) ? 1 : -1];
typedef char BulletStateOffset[(offsetof(BulletTransformView, state) == 0x512) ? 1 : -1];
typedef char BulletLifetimeOffset[(offsetof(BulletTransformView, lifetime) == 0xa14) ? 1 : -1];

typedef char BulletSpawnAngleOffset[(offsetof(BulletSpawnPattern, angle) == 0x10) ? 1 : -1];
typedef char BulletSpawnSpeedOffset[(offsetof(BulletSpawnPattern, speed1) == 0x18) ? 1 : -1];
typedef char BulletTransformSize[(sizeof(BulletTransformView) == 0xa34) ? 1 : -1];
typedef char BulletManagerPoolOffset[(offsetof(BulletManagerTransformView, bullets) == 0x64) ? 1 : -1];
typedef char BulletManagerDocumentOffset[(offsetof(BulletManagerTransformView, document) == 0x4fc0d8) ? 1 : -1];

typedef char BulletNextDrawOffset[(offsetof(BulletTransformView, nextDraw) == 0x518) ? 1 : -1];
typedef char BulletDrawBucketOffset[(offsetof(BulletTransformView, drawBucketIndex) == 0x528) ? 1 : -1];
typedef char BulletManagerHeadsOffset[(offsetof(BulletManagerTransformView, drawHeads) == 0x14) ? 1 : -1];
typedef char BulletManagerTailsOffset[(offsetof(BulletManagerTransformView, drawTails) == 0x2c) ? 1 : -1];
