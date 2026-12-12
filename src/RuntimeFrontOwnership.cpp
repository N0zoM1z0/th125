#include "RuntimeFrontOwnership.hpp"
#include "AnimationDocumentLifetime.hpp"
#include "CallbackTaskRuntime.hpp"
#include "DebugTextOwnership.hpp"
#include "ScoreDataRelease.hpp"
#include "MainRuntime.hpp"
#include <new>

namespace
{
__forceinline void RemoveFrontTask(CallbackTaskView *task)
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

__forceinline void ReleaseFrontSlot(int index)
{
    AnimationDocumentView **slot =
        &reinterpret_cast<AnimationDocumentSlotsView *>(g_AnimationManager)->documents[index];
    AnimationDocumentView *document = *slot;
    if (document)
    {
        DestroyAnimationDocumentContents(document);
        ::operator delete(*slot);
        *slot = 0;
    }
}
}

RuntimeFrontOwnedStorage::~RuntimeFrontOwnedStorage()
{
    reinterpret_cast<RuntimeThreadView *>(&loader)->Stop();
    RemoveFrontTask(tickTask);
    RemoveFrontTask(drawTask);
    ReleaseRuntimeFrontResources();
    ReleaseFrontSlot(1);
    DebugTextOwnedStorage *text = reinterpret_cast<DebugTextOwnedStorage *>(g_DebugTextManager);
    g_RuntimeFront = 0;
    if (text)
        delete text;
    ReleaseFrontSlot(0);
    SaveBestShotData();
    if (g_ScoreData)
        delete g_ScoreData;
    g_ScoreData = 0;
}
