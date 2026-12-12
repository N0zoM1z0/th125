#include "DebugTextOwnership.hpp"
#include "AnimationDocumentLifetime.hpp"
#include "CallbackTaskRuntime.hpp"
#include "MainRuntime.hpp"
#include <string.h>

namespace
{
__forceinline void RemoveDebugTextTask(CallbackTaskView *task)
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

__forceinline void ReleaseDebugTextDocument(int index)
{
    AnimationDocumentView **slot =
        &reinterpret_cast<AnimationDocumentSlotsView *>(g_AnimationManager)->documents[index];
    if (*slot)
    {
        DestroyAnimationDocumentContents(*slot);
        ::operator delete(*slot);
        *slot = 0;
    }
}
}

DebugTextOwnedStorage::DebugTextOwnedStorage()
{
    memset(this, 0, sizeof(*this));
    flags |= 2;
    scaleX = 1.0f;
    scaleY = 1.0f;
    g_DebugTextManager = reinterpret_cast<DebugTextManagerView *>(this);
    color = 0xffffffff;
    unknown1c80c = 0;
    defaultAdvance = 9;
    unknown1c820 = 1;
    unknown1c824 = 1;
}

DebugTextOwnedStorage::~DebugTextOwnedStorage()
{
    RemoveDebugTextTask(tick);
    RemoveDebugTextTask(draw);
    RemoveDebugTextTask(overlay);
    ReleaseDebugTextDocument(2);
    ReleaseDebugTextDocument(0);
    g_DebugTextManager = 0;
}

unsigned int DebugTextOwnedStorage::StorageSize()
{
    return sizeof(*this);
}

DebugTextOwnedStorage *CreateDebugTextManager()
{
    DebugTextOwnedStorage *self = new DebugTextOwnedStorage;
    if (InitializeDebugTextManager(reinterpret_cast<DebugTextManagerView *>(self)))
    {
        delete self;
        return 0;
    }
    return self;
}

void ReleaseDebugTextManager()
{
    DebugTextOwnedStorage *self = reinterpret_cast<DebugTextOwnedStorage *>(g_DebugTextManager);
    if (self) delete self;
}
