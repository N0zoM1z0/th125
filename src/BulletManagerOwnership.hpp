#pragma once
#include "BulletManager.hpp"
#include "CallbackTask.hpp"

struct OwnedBulletTimerBlock
{
    CreatedAnimationTimerView time;
    unsigned char payload[0x20];
};

struct OwnedBulletStorage
{
    unsigned int flags;
    int offscreenCullDelay;
    CreatedAnimationVmView vm;
    unsigned char unknown4c4[0x6dc - 0x4c4];
    OwnedBulletTimerBlock transforms[13];
    unsigned char unknown980[4];
    CreatedAnimationTweenView<0x30> positionTween;
    CreatedAnimationTweenView<0x10> scalarTween;
    float scale;
    CreatedAnimationTimerView despawnTime, lifetime;
    unsigned char unknowna28[0xc];
};
typedef char OwnedBulletStorageSize[(sizeof(OwnedBulletStorage) == 0xa34) ? 1 : -1];
typedef char OwnedBulletTimerOffset[(offsetof(OwnedBulletStorage, transforms) == 0x6dc) ? 1 : -1];
typedef char OwnedBulletPositionOffset[(offsetof(OwnedBulletStorage, positionTween) == 0x984) ? 1 : -1];
typedef char OwnedBulletLifetimeOffset[(offsetof(OwnedBulletStorage, lifetime) == 0xa14) ? 1 : -1];

struct OwnedBulletManager
{
    unsigned char unknown000[8];
    CallbackTaskView *tickTask, *drawTask;
    BulletTransformView *bulletCursor;
    unsigned char unknown014[0x64 - 0x14];
    OwnedBulletStorage bullets[2001];
    AnimationDocumentView *document;

    OwnedBulletManager();
    ~OwnedBulletManager();
};
typedef char OwnedBulletManagerSize[(sizeof(OwnedBulletManager) == 0x4fc0dc) ? 1 : -1];
typedef char OwnedBulletManagerDocument[(offsetof(OwnedBulletManager, document) == 0x4fc0d8) ? 1 : -1];

int __stdcall InitializeBulletManager(OwnedBulletManager *self);
void ResetBulletManager();
OwnedBulletManager *CreateBulletManager();
void DeleteBulletManager();
