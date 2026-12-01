#pragma once
#include "CallbackTask.hpp"
#include "StageTimer.hpp"
#include <stddef.h>

struct AnimationDocumentView;
struct CreatedAnimationVmView;
struct StageFileHeaderView { short objectCount; };
struct StageObjectHeaderView
{
    unsigned char unknown000[3];
    unsigned char enabled;
    unsigned char unknown004[0x1c - 4];
};
struct StageAnimationRecordView
{
    short opcode, size, script, animationIndex;
};

// Observed stage-script prefix; file and VM allocations have separate owners.
struct StageScriptView
{
    unsigned char unknown000[8];
    CallbackTaskView *tickTask, *drawTask;
    StageFileHeaderView *file;
    StageObjectHeaderView **objects;
    unsigned char unknown018[4];
    int initialFrame;
    unsigned char unknown020[0x4c - 0x20];
    int currentFrame;
    unsigned char unknown050[0x1c4 - 0x50];
    AnimationDocumentView *document;
    CreatedAnimationVmView *animations;
    unsigned char unknown1cc[0x3614 - 0x1cc];
    unsigned int flags;
    StageTimerView delay;
    unsigned char unknown362c[0x3658 - 0x362c];
    CallbackTaskView *extraTask;
};

extern StageScriptView *g_StageScript;
void InitializeStageAnimations();
void DelayStageScene();

typedef char StageObjectHeaderSize[(sizeof(StageObjectHeaderView) == 0x1c) ? 1 : -1];
typedef char StageAnimationRecordSize[(sizeof(StageAnimationRecordView) == 8) ? 1 : -1];
typedef char StageDocumentOffset[(offsetof(StageScriptView, document) == 0x1c4) ? 1 : -1];
typedef char StageDelayOffset[(offsetof(StageScriptView, delay) == 0x3618) ? 1 : -1];
typedef char StageExtraTaskOffset[(offsetof(StageScriptView, extraTask) == 0x3658) ? 1 : -1];
