#pragma once
#include "AnimationCreation.hpp"
#include "CallbackTask.hpp"

struct PlayerTimedRecordView
{
    CreatedAnimationTimerView time;
    unsigned char unknown014[0x28];
};

struct PlayerEffectsView
{
    unsigned char unknown000[0x1c];
    unsigned int animationIds[9], animationId40, animationId44;
    CreatedAnimationVmView vms[4];
    unsigned char unknown1338[0x1350 - 0x1338];
    CreatedAnimationTimerView timer0, timer1, timer2, timer3;
};

struct PlayerSystemView
{
    unsigned int flags;
    unsigned char unknown004[4];
    CallbackTaskView *tickTask, *drawTask;
    int state;
    AnimationDocumentView *document;
    CreatedAnimationVmView vm;
    unsigned char unknown4d4[0x5d4 - 0x4d4];
    CameraVector collisionExtents[3];
    CameraVector position;
    int fixedX, fixedY;
    int axisSpeedX, axisSpeedY, diagonalSpeedX, diagonalSpeedY;
    unsigned char unknown61c[0x644 - 0x61c];
    unsigned char *playerData;
    CreatedAnimationTimerView timer0, timer1;
    PlayerTimedRecordView timedRecords[128];
    unsigned int animationId;
    unsigned char unknown2474[0x2480 - 0x2474];
    CallbackTaskView *extraDrawTask;
    PlayerEffectsView effects;
    unsigned char unknown3824[0x3878 - 0x3824];
    float effectScale;
    unsigned char unknown387c[0x3898 - 0x387c];

    PlayerSystemView();
    ~PlayerSystemView();
    int Initialize();
};

extern PlayerSystemView *g_PlayerSystem;
PlayerSystemView *CreatePlayerSystem();

typedef char PlayerTimedRecordSize[(sizeof(PlayerTimedRecordView) == 0x3c) ? 1 : -1];
typedef char PlayerEffectsSize[(sizeof(PlayerEffectsView) == 0x13a0) ? 1 : -1];
typedef char PlayerSystemSize[(sizeof(PlayerSystemView) == 0x3898) ? 1 : -1];
typedef char PlayerSystemVmOffset[(offsetof(PlayerSystemView, vm) == 0x18) ? 1 : -1];
typedef char PlayerSystemExtentsOffset[(offsetof(PlayerSystemView, collisionExtents) == 0x5d4) ? 1 : -1];
typedef char PlayerSystemPositionOffset[(offsetof(PlayerSystemView, position) == 0x5f8) ? 1 : -1];
typedef char PlayerSystemSpeedOffset[(offsetof(PlayerSystemView, axisSpeedX) == 0x60c) ? 1 : -1];
typedef char PlayerSystemTimerOffset[(offsetof(PlayerSystemView, timer0) == 0x648) ? 1 : -1];
typedef char PlayerSystemRecordsOffset[(offsetof(PlayerSystemView, timedRecords) == 0x670) ? 1 : -1];
typedef char PlayerSystemEffectsOffset[(offsetof(PlayerSystemView, effects) == 0x2484) ? 1 : -1];
typedef char PlayerSystemEffectsVmOffset[(offsetof(PlayerSystemView, effects) + offsetof(PlayerEffectsView, vms) == 0x24cc) ? 1 : -1];
typedef char PlayerEffectsIdsOffset[(offsetof(PlayerEffectsView, animationIds) == 0x1c) ? 1 : -1];
typedef char PlayerSystemEffectScaleOffset[(offsetof(PlayerSystemView, effectScale) == 0x3878) ? 1 : -1];
typedef char PlayerSystemLastTimersOffset[(offsetof(PlayerSystemView, effects) + offsetof(PlayerEffectsView, timer0) == 0x37d4) ? 1 : -1];
