#include "StageSceneLifecycle.hpp"
#include "StageSceneLoad.hpp"
#include "StageSceneRenderState.hpp"
#include "GameState.hpp"
#include "ErrorLog.hpp"

namespace
{
struct StageInitialTimer : StageTimerView
{
    __forceinline void SetFrame(int frame)
    {
        if (!(flags & 1))
        {
            fraction = 0.0f;
            current = 0;
            previous = -999999;
            scale = &g_AnimationTimeScale;
            flags |= 1;
        }
        current = 0;
        fraction = 0.0f;
        previous = frame;
    }
};
struct StageLifecycleFields
{
    unsigned char unknown000[8];
    CallbackTaskView *tickTask, *drawTask;
    unsigned char unknown010[0x38 - 0x10];
    StageInitialTimer time;
    unsigned char unknown04c[0x94 - 0x4c];
    int reset094;
    unsigned char unknown098[0xe0 - 0x98];
    int reset0e0;
    unsigned char unknown0e4[0x27ac - 0xe4];
    float distanceSquared;
    unsigned char unknown27b0[0x3614 - 0x27b0];
    unsigned int flags;
    unsigned char unknown3618[0x362c - 0x3618];
    int variant, age;
    unsigned char unknown3634[0x3658 - 0x3634];
    CallbackTaskView *extraTask;
    unsigned char unknown365c[8];
    StageOverlayCameraView camera;
};
typedef char StageLifecycleCameraOffset[(offsetof(StageLifecycleFields, camera) == 0x3664) ? 1 : -1];

__forceinline CameraVector MakeStageVector(float x, float y, float z)
{
    CameraVector value;
    value.x = x;
    value.y = y;
    value.z = z;
    return value;
}

__forceinline CallbackTaskView *MakeStageTask(TaskCallback callback, StageScriptView *stage)
{
    CallbackTaskView *task = new CallbackTaskView;
    task->callback = callback;
    task->initialize = 0;
    task->remove = 0;
    task->context = stage;
    task->flags.value = (task->flags.value & ~2u) | 1u;
    return task;
}
}

extern const char g_StageSceneLoadError[] = "\x83\x58\x83\x65\x81\x5b\x83\x57\x83\x66\x81\x5b\x83\x5e\x82\xaa\x93\xc7\x82\xdd\x8d\x9e\x82\xdf\x82\xdc\x82\xb9\x82\xf1\x81\x42\x83\x66\x81\x5b\x83\x5e\x82\xaa\x89\xf3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\x0d\x0a";

int __stdcall InitializeStageSceneStorage(StageScriptView *self, const char *filename)
{
    StageLifecycleFields *stage = reinterpret_cast<StageLifecycleFields *>(self);
    stage->variant = g_GameState.currentSceneIndex;
    g_StageScript = self;
    if (LoadStageSceneStorage(self, filename))
    {
        AppendErrorLog(&g_RuntimeLog, g_StageSceneLoadError);
        return -1;
    }
    stage->camera = Runtime().cameras[2];
    stage->camera.view.position = MakeStageVector(0.0f, 0.0f, -600.0f);
    stage->camera.view.direction = MakeStageVector(0.0f, 300.0f, 600.0f);
    stage->camera.view.up = MakeStageVector(0.0f, 1.0f, 0.0f);
    stage->camera.view.eyeOffset = MakeStageVector(0.0f, 0.0f, 0.0f);
    stage->distanceSquared = 9610000.0f;

    CallbackTaskView *task = MakeStageTask(StageSceneTickCallback, self);
    RegisterTickTask(task, 13);
    stage->tickTask = task;
    task = MakeStageTask(StageSceneDrawCallback, self);
    RegisterDrawTask(task, 2);
    stage->drawTask = task;
    task = MakeStageTask(StageSceneOverlayCallback, self);
    RegisterDrawTask(task, 5);
    stage->extraTask = task;
    stage->age = 0;
    stage->time.SetFrame(-1);
    stage->flags |= 1;
    stage->reset094 = 0;
    stage->reset0e0 = 0;
    return 0;
}
