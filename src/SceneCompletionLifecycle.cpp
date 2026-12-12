#include "SceneCompletionLifecycle.hpp"
#include "CallbackTaskRuntime.hpp"
#include "AnimationVmActions.hpp"
#include "MainRuntime.hpp"
#include <string.h>

namespace
{
__forceinline void RemoveSceneCompletionTask(CallbackTaskView *task)
{
    CallbackTaskRuntimeView *manager =
        reinterpret_cast<CallbackTaskRuntimeView *>(g_CallbackTaskManager);
    if (!task) return;
    if (g_MainRuntime.flags & 0x8000u)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[0]);
        ++g_MainRuntime.criticalDepth[0];
    }
    manager->RemoveTask(task);
    if (g_MainRuntime.flags & 0x8000u)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);
        --g_MainRuntime.criticalDepth[0];
    }
}
__forceinline void RetireFollower(AnimationVmId &id)
{
    RetireAnimationVmById(id);
    id.value = 0;
}
}

inline SceneCompletionOwner::SceneCompletionOwner()
{
    memset(this, 0, sizeof(*this));
    objectFlags |= 2;
    g_SceneCompletionTiming = reinterpret_cast<SceneCompletionTimingView *>(this);
}

SceneCompletionOwner::~SceneCompletionOwner()
{
    RetireFollower(followerIds[0]);
    RetireFollower(followerIds[1]);
    RetireFollower(followerIds[2]);
    RemoveSceneCompletionTask(tickTask);
    RemoveSceneCompletionTask(drawTask);
    g_SceneCompletionTiming = 0;
}

SceneCompletionOwner *CreateSceneCompletion()
{
    SceneCompletionOwner *stage = new SceneCompletionOwner;
    if (RegisterSceneCompletion(stage))
    {
        delete stage;
        return 0;
    }
    return stage;
}

void ReleaseSceneCompletion()
{
    SceneCompletionOwner *stage = reinterpret_cast<SceneCompletionOwner *>(g_SceneCompletionTiming);
    if (stage) delete stage;
}

void EnableSceneCompletionTasks()
{
    SceneCompletionOwner *stage = reinterpret_cast<SceneCompletionOwner *>(g_SceneCompletionTiming);
    if (stage->tickTask) stage->tickTask->flags.value |= 2u;
    if (stage->drawTask) stage->drawTask->flags.value |= 2u;
}
