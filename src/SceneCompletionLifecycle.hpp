#pragma once
#include "SceneCompletionUpdate.hpp"
#include "CallbackTask.hpp"

#pragma pack(push, 4)
struct SceneCompletionOwner
{
    unsigned int objectFlags, unknown004;
    CallbackTaskView *tickTask, *drawTask;
    AnimationVmId effectId, followerIds[3], positionVmId;
    CreatedAnimationTimerView time;
    int sceneIndex;
    unsigned int flags;
    int score, scoreInitial, scoreDuration, recordIndex;
    int activeFrames, frameCountAtFinish;
    double clockStarted, roundedElapsed;
    int recordCode;
    CameraVector position;
    char name[0x48];

    SceneCompletionOwner();
    ~SceneCompletionOwner();
};
#pragma pack(pop)
typedef char SceneCompletionOwnerSize[(sizeof(SceneCompletionOwner) == 0xc0) ? 1 : -1];
typedef char SceneCompletionOwnerTimer[(offsetof(SceneCompletionOwner, time) == 0x24) ? 1 : -1];
typedef char SceneCompletionOwnerName[(offsetof(SceneCompletionOwner, name) == 0x78) ? 1 : -1];

int __stdcall RegisterSceneCompletion(SceneCompletionOwner *stage);
SceneCompletionOwner *CreateSceneCompletion();
void ReleaseSceneCompletion();
void EnableSceneCompletionTasks();
void FinishSceneCompletion();
