#pragma once
#include "AnimationCreation.hpp"
#include "StageSceneLifecycle.hpp"
#include "AnimationIdCollection.hpp"

// Complete allocation with the two embedded VM arrays observed in the
// constructor and destructor. Keep the script view as an interface projection.
struct StageSceneOwnedStorage
{
    unsigned int flags;
    unsigned char unknown004[4];
    CallbackTaskView *tickTask, *drawTask;
    StageFileHeaderView *file;
    unsigned char unknown014[0x24 - 0x14];
    CreatedAnimationTimerView timer0, timer1;
    unsigned char unknown04c[0x80 - 0x4c];
    CreatedAnimationTimerView timer2;
    unsigned char unknown094[0xcc - 0x94];
    CreatedAnimationTimerView timer3;
    unsigned char unknown0e0[0x118 - 0xe0];
    CreatedAnimationTimerView timer4;
    unsigned char unknown12c[0x1a4 - 0x12c];
    CreatedAnimationTimerView timer5;
    unsigned char unknown1b8[0x1c8 - 0x1b8];
    CreatedAnimationVmView *animations;
    CreatedAnimationVmView first[8];
    unsigned char unknown27ac[0x27d4 - 0x27ac];
    CreatedAnimationVmView second[3];
    unsigned char unknown3608[0x3618 - 0x3608];
    CreatedAnimationTimerView timer6;
    int variant, age;
    AnimationIdCollectionView *bindings;
    unsigned char unknown3638[0x3658 - 0x3638];
    CallbackTaskView *extraTask;
    unsigned char *source;
    unsigned char unknown3660[0x377c - 0x3660];

    StageSceneOwnedStorage();
    ~StageSceneOwnedStorage();
};
typedef char StageOwnedFirstOffset[(offsetof(StageSceneOwnedStorage, first) == 0x1cc) ? 1 : -1];
typedef char StageOwnedSecondOffset[(offsetof(StageSceneOwnedStorage, second) == 0x27d4) ? 1 : -1];
typedef char StageOwnedBindingsOffset[(offsetof(StageSceneOwnedStorage, bindings) == 0x3634) ? 1 : -1];
typedef char StageOwnedExtraOffset[(offsetof(StageSceneOwnedStorage, extraTask) == 0x3658) ? 1 : -1];
typedef char StageOwnedSize[(sizeof(StageSceneOwnedStorage) == 0x377c) ? 1 : -1];

StageSceneOwnedStorage *__stdcall CreateStageSceneStorage(const char *filename);
