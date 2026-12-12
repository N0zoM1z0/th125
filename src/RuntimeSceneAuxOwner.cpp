#include "RuntimeSceneAuxOwner.hpp"
#include "CallbackTaskRuntime.hpp"
#include "AnimationDocumentLifetime.hpp"
#include "MainRuntime.hpp"
#include <new>

namespace
{
__forceinline void RemoveAuxTask(CallbackTaskView *task)
{
    CallbackTaskRuntimeView *manager = reinterpret_cast<CallbackTaskRuntimeView *>(g_CallbackTaskManager);
    if (!task) return;
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[0]);
        ++g_MainRuntime.criticalDepth[0];
    }
    manager->RemoveTask(task);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);
        --g_MainRuntime.criticalDepth[0];
    }
}
}

void __stdcall DestroyRuntimeSceneAuxContents(RuntimeSceneAuxOwnerView *owner)
{
    RemoveAuxTask(owner->tickTask);
    RemoveAuxTask(owner->drawTask);
    AnimationDocumentView **slot =
        &reinterpret_cast<AnimationDocumentSlotsView *>(g_AnimationManager)->documents[31];
    AnimationDocumentView *document = *slot;
    if (document)
    {
        DestroyAnimationDocumentContents(document);
        ::operator delete(*slot);
        *slot = 0;
    }
    g_RuntimeSceneAuxOwner = 0;
}
