#include "SceneMessage.hpp"
#include "SceneMessageCallbacks.hpp"
#include "CallbackTaskRuntime.hpp"

SceneMessageView::~SceneMessageView()
{
    reinterpret_cast<CallbackTaskRuntimeView *>(g_CallbackTaskManager)->RemoveTaskLocked(tickTask);
    reinterpret_cast<CallbackTaskRuntimeView *>(g_CallbackTaskManager)->RemoveTaskLocked(drawTask);
}

int __fastcall RemoveSceneMessage(void *context)
{
    delete static_cast<SceneMessageView *>(context);
    return 0;
}
