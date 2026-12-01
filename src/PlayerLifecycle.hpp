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
    unsigned char unknown000[0x48];
    CreatedAnimationVmView vms[4];
    unsigned char unknown1338[0x1350 - 0x1338];
    CreatedAnimationTimerView timer0, timer1, timer2, timer3;
};

struct PlayerSystemView
{
    unsigned int flags;
    unsigned char unknown004[4];
    CallbackTaskView *tickTask, *drawTask;
    unsigned char unknown010[4];
    AnimationDocumentView *document;
    CreatedAnimationVmView vm;
    unsigned char unknown4d4[0x644 - 0x4d4];
    unsigned char *playerData;
    CreatedAnimationTimerView timer0, timer1;
    PlayerTimedRecordView timedRecords[128];
    unsigned char unknown2470[0x2480 - 0x2470];
    CallbackTaskView *extraDrawTask;
    PlayerEffectsView effects;
    unsigned char unknown3824[0x3898 - 0x3824];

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
typedef char PlayerSystemTimerOffset[(offsetof(PlayerSystemView, timer0) == 0x648) ? 1 : -1];
typedef char PlayerSystemRecordsOffset[(offsetof(PlayerSystemView, timedRecords) == 0x670) ? 1 : -1];
typedef char PlayerSystemEffectsOffset[(offsetof(PlayerSystemView, effects) == 0x2484) ? 1 : -1];
typedef char PlayerSystemEffectsVmOffset[(offsetof(PlayerSystemView, effects) + offsetof(PlayerEffectsView, vms) == 0x24cc) ? 1 : -1];
typedef char PlayerSystemLastTimersOffset[(offsetof(PlayerSystemView, effects) + offsetof(PlayerEffectsView, timer0) == 0x37d4) ? 1 : -1];
