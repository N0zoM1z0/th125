#pragma once
#include "CameraVector.hpp"
#include "SecondaryProgram.hpp"

namespace EnemyPhoto
{
struct PhotoEnemy;
struct PhotoEnemyMovement;
struct PhotoEnemyVtable
{
    const void *unknown000[5];
    void (__thiscall *destroy)(PhotoEnemy *enemy, unsigned int flags);
};
struct PhotoEnemyScriptAllocation
{
    void *data;
    PhotoEnemyScriptAllocation *next;
};
struct PhotoEnemyScriptCall
{
    void *context;
    unsigned char unknown004[0x24];
    unsigned int flags;
};
struct ShotRewardBurst
{
    int centerDrop, count, pending;
    float radiusX, radiusY;

    void Scatter(const CameraVector &position);
};
struct PhotoEnemy
{
    PhotoEnemyVtable *vtable;
    SecondaryVm *current;
    SecondaryVm root;
    PhotoEnemyScriptCall calls[9];
    SecondaryProgramView *program;
    SecondaryVm *scriptBase;
    PhotoEnemyScriptAllocation *scriptAllocations;
    int unknown11b8;
    void (__fastcall *onShotFinished)(PhotoEnemy *);
    unsigned char unknown11c0[0x11f4 - 0x11c0];
    CameraVector position;
    unsigned char unknown1200[0x1290 - 0x1200];
    float radius;
    unsigned char unknown1294[4];
    float dropRadius;
    unsigned char unknown129c[0x3954 - 0x129c];
    ShotRewardBurst shotRewards;
    int captureSound, captureAnimation, captureDocument;
    unsigned char unknown3974[0x39c4 - 0x3974];
    unsigned int flags;
    unsigned char unknown39c8[0x3a74 - 0x39c8];
    const char *captureScript;

    void FreeScriptAllocations();
    void ResetScriptState();
};
struct PhotoEnemyLink
{
    PhotoEnemy *enemy;
    PhotoEnemyLink *next;
};
typedef char PhotoEnemyScriptLayout[(offsetof(PhotoEnemy, calls) == 0x1020 &&
    offsetof(PhotoEnemy, program) == 0x11ac && offsetof(PhotoEnemy, scriptAllocations) == 0x11b4) ? 1 : -1];
typedef char PhotoEnemyCaptureLayout[(offsetof(PhotoEnemy, onShotFinished) == 0x11bc &&
    offsetof(PhotoEnemy, position) == 0x11f4 && offsetof(PhotoEnemy, shotRewards) == 0x3954 &&
    offsetof(PhotoEnemy, captureAnimation) == 0x396c && offsetof(PhotoEnemy, flags) == 0x39c4 &&
    offsetof(PhotoEnemy, captureScript) == 0x3a74) ? 1 : -1];

int __stdcall FinishShotEnemy(PhotoEnemy *enemy);
}

int __stdcall TickPhotoEnemyMotion(EnemyPhoto::PhotoEnemyMovement *motion);
