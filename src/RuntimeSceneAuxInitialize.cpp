#include "RuntimeSceneAuxOwner.hpp"
#include "StageTimer.hpp"
#include "RuntimeWorker.hpp"
#include "AnimationDocumentLifetime.hpp"
#include "ErrorLog.hpp"

extern const char g_RuntimeFrontAnimationError[];
extern const char g_RuntimeSceneAuxAnimation[] = "help.anm";

int __stdcall UpdateRuntimeSceneAux(RuntimeSceneAuxOwnerView *owner);

namespace
{
struct AuxInitializationView
{
    unsigned int flags, unknown004;
    CallbackTaskView *tickTask, *drawTask;
    int state;
    StageTimerView time;
    unsigned char unknown028[0x12c - 0x28];
    AnimationDocumentView *document;
};
typedef char AuxDocumentOffset[(offsetof(AuxInitializationView, document) == 0x12c) ? 1 : -1];

__forceinline CallbackTaskView *CreateAuxTask(RuntimeSceneAuxOwnerView *owner, TaskCallback callback)
{
    CallbackTaskView *task = new CallbackTaskView;
    task->callback = callback;
    task->initialize = 0;
    task->remove = 0;
    task->context = owner;
    task->flags.value = (task->flags.value & ~2u) | 1u;
    return task;
}
}

void LoadRuntimeSceneAuxResources()
{
    AnimationDocumentView *document = LoadAnimationDocumentSlot(31, g_RuntimeSceneAuxAnimation);
    AuxInitializationView *owner = reinterpret_cast<AuxInitializationView *>(g_RuntimeSceneAuxOwner);
    owner->document = document;
    if (!document)
    {
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeFrontAnimationError);
        return;
    }
    g_MainRuntime.sceneAssetWorkerActive = 0;
    g_MainRuntime.sceneAssetExitRequested = 1;
    owner->tickTask->flags.value |= 2;
    owner->drawTask->flags.value |= 2;
}

int __fastcall RuntimeSceneAuxTickCallback(void *context)
{
    return UpdateRuntimeSceneAux(static_cast<RuntimeSceneAuxOwnerView *>(context));
}

int __fastcall RuntimeSceneAuxDrawCallback(void *)
{
    return 1;
}

int __stdcall InitializeRuntimeSceneAux(RuntimeSceneAuxOwnerView *owner)
{
    CallbackTaskView *task = CreateAuxTask(owner, RuntimeSceneAuxTickCallback);
    RegisterTickTask(task, 10);
    owner->tickTask = task;
    task = CreateAuxTask(owner, RuntimeSceneAuxDrawCallback);
    RegisterDrawTask(task, 62);
    owner->drawTask = task;
    StartRuntimeWorker(&g_MainRuntime, reinterpret_cast<RuntimeThreadProcedure>(LoadRuntimeSceneAuxResources));

    AuxInitializationView *view = reinterpret_cast<AuxInitializationView *>(owner);
    unsigned int flags = view->time.flags;
    if (!(flags & 1))
    {
        view->time.fraction = 0.0f;
        view->time.current = 0;
        view->time.previous = -999999;
        view->time.scale = &g_AnimationTimeScale;
        view->time.flags = flags | 1;
    }
    view->time.fraction = 0.0f;
    view->time.current = 0;
    view->time.previous = -1;
    view->state = 0;
    return 0;
}
