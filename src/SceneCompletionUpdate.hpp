#pragma once
#include "AnimationCreation.hpp"
#include "SceneCompletionTiming.hpp"

#pragma pack(push, 4)
struct SceneCompletionUpdateView
{
    unsigned char unknown000[0x14];
    AnimationVmId followerIds[3], positionVmId;
    StageTimerView time;
    int sceneIndex;
    unsigned int flags;
    int score, scoreInitial, scoreDuration, recordIndex;
    int activeFrames, frameCountAtFinish;
    double clockStarted, roundedElapsed;
    int recordCode;
    CameraVector position;
};
#pragma pack(pop)

typedef char SceneCompletionUpdateTimer[(offsetof(SceneCompletionUpdateView, time) == 0x24) ? 1 : -1];
typedef char SceneCompletionUpdateFlags[(offsetof(SceneCompletionUpdateView, flags) == 0x3c) ? 1 : -1];
typedef char SceneCompletionUpdatePosition[(offsetof(SceneCompletionUpdateView, position) == 0x6c) ? 1 : -1];
int __stdcall UpdateSceneCompletionState(SceneCompletionUpdateView *self);
int __fastcall SceneCompletionTickCallback(void *context);
