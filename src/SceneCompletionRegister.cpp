#include "SceneCompletionLifecycle.hpp"

namespace
{
// The shipped draw callback does no work; its task is still registered.
int __fastcall SceneCompletionDrawCallback(void *)
{
    return 1;
}

__forceinline CallbackTaskView *MakeCompletionTask(SceneCompletionOwner *stage, TaskCallback callback)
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

int __stdcall RegisterSceneCompletion(SceneCompletionOwner *stage)
{
    CallbackTaskView *tick = MakeCompletionTask(stage, SceneCompletionTickCallback);
    RegisterTickTask(tick, 25);
    stage->tickTask = tick;
    CallbackTaskView *draw = MakeCompletionTask(stage, SceneCompletionDrawCallback);
    RegisterDrawTask(draw, 10);
    // Publish the registered task before inspecting the timer state.
    static_cast<CallbackTaskView * volatile &>(stage->drawTask) = draw;
    unsigned int timerFlags = static_cast<const volatile unsigned int &>(stage->time.flags);
    if (!(timerFlags & 1))
    {
        stage->time.fraction = 0.0f;
        stage->time.current = 0;
        stage->time.previous = -999999;
        stage->time.scale = &g_AnimationTimeScale;
        stage->time.flags = timerFlags | 1;
    }
    stage->time.fraction = 0.0f;
    stage->time.current = 0;
    stage->time.previous = -1;
    return 0;
}
