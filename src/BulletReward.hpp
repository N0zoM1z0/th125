#pragma once
#include "AnimationCreation.hpp"
#include "BulletTransform.hpp"
#include "CallbackTask.hpp"

struct BulletRewardVelocityView
{
    float x, y, z;
    void FromAngleMagnitude(float angle, float magnitude);
};

struct BulletRewardView
{
    CreatedAnimationVmView vm;
    unsigned int pickupEffectId;
    BulletVectorView position;
    BulletRewardVelocityView velocity;
    float acceleration;
    StageTimerView time;
    int active;
};

struct BulletRewardManagerView
{
    unsigned char unknown000[0x14];
    BulletRewardView items[200];
    int cursor, count;
    float chargeScale;
    CallbackTaskView *tickTask, *drawTask;
};
extern BulletRewardManagerView *g_BulletRewardManager;

typedef char BulletRewardSize[(sizeof(BulletRewardView) == 0x4f4) ? 1 : -1];
typedef char BulletRewardPositionOffset[(offsetof(BulletRewardView, position) == 0x4c0) ? 1 : -1];
typedef char BulletRewardTimerOffset[(offsetof(BulletRewardView, time) == 0x4dc) ? 1 : -1];
typedef char BulletRewardActiveOffset[(offsetof(BulletRewardView, active) == 0x4f0) ? 1 : -1];
typedef char BulletRewardCursorOffset[(offsetof(BulletRewardManagerView, cursor) == 0x3deb4) ? 1 : -1];
typedef char BulletRewardCountOffset[(offsetof(BulletRewardManagerView, count) == 0x3deb8) ? 1 : -1];
typedef char BulletRewardChargeScaleOffset[(offsetof(BulletRewardManagerView, chargeScale) == 0x3debc) ? 1 : -1];
typedef char BulletRewardManagerSize[(sizeof(BulletRewardManagerView) == 0x3dec8) ? 1 : -1];

int __stdcall SpawnBulletReward(const BulletVectorView *position, int color);
