#include "StageSceneOwnership.hpp"
#include "AnimationDocumentLifetime.hpp"
#include "CallbackTaskRuntime.hpp"
#include "GameState.hpp"
#include "MainRuntime.hpp"
#include <stdlib.h>
#include <string.h>

extern StageScriptView *g_SecondaryStageScript;

namespace
{
__forceinline void RemoveStageTask(CallbackTaskView *task)
{
    CallbackTaskRuntimeView *manager =
        reinterpret_cast<CallbackTaskRuntimeView *>(g_CallbackTaskManager);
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

StageSceneOwnedStorage::StageSceneOwnedStorage()
{
    memset(this, 0, sizeof(*this));
    flags |= 2;
}

StageSceneOwnedStorage::~StageSceneOwnedStorage()
{
    RemoveStageTask(tickTask);
    RemoveStageTask(drawTask);
    RemoveStageTask(extraTask);

    if (file)
    {
        free(file);
        file = 0;
    }
    if (source)
    {
        free(source);
        source = 0;
    }
    source = 0;
    if (animations)
    {
        free(animations);
        animations = 0;
    }
    AnimationIdCollectionView *collection = bindings;
    if (collection)
    {
        ReleaseAnimationIdCollection(collection);
        ::operator delete(collection);
        bindings = 0;
    }
    if (!(g_GameState.flags & 1))
    {
        int index = (variant & 1) + 3;
        if (index >= 0 && static_cast<unsigned int>(index) < 32u)
        {
            AnimationDocumentView **slot = &
                reinterpret_cast<AnimationDocumentSlotsView *>(g_AnimationManager)->documents[index];
            AnimationDocumentView *document = *slot;
            if (document)
            {
                DestroyAnimationDocumentContents(document);
                ::operator delete(*slot);
                *slot = 0;
            }
        }
    }
    if (g_StageScript == reinterpret_cast<StageScriptView *>(this))
        g_StageScript = 0;
    if (g_SecondaryStageScript == reinterpret_cast<StageScriptView *>(this))
        g_SecondaryStageScript = 0;
}

StageSceneOwnedStorage *__stdcall CreateStageSceneStorage(const char *filename)
{
    StageSceneOwnedStorage *self = new StageSceneOwnedStorage;
    if (InitializeStageSceneStorage(reinterpret_cast<StageScriptView *>(self), filename))
    {
        delete self;
        return 0;
    }
    return self;
}
