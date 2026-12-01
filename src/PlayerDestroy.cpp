#include "PlayerResources.hpp"
#include "AnimationDocumentMarks.hpp"
#include "AnimationRuntime.hpp"
#include "CallbackTaskRuntime.hpp"
#include "MainRuntime.hpp"
#include <stdlib.h>

PlayerSystemView::~PlayerSystemView()
{
    reinterpret_cast<CallbackTaskRuntimeView *>(g_CallbackTaskManager)->RemoveTaskLocked(tickTask);
    reinterpret_cast<CallbackTaskRuntimeView *>(g_CallbackTaskManager)->RemoveTaskLocked(drawTask);
    reinterpret_cast<CallbackTaskRuntimeView *>(g_CallbackTaskManager)->RemoveTaskLocked(extraDrawTask);
    g_PlayerSystem = 0;
    if (*reinterpret_cast<const int *>(
        reinterpret_cast<const unsigned char *>(&g_MainRuntime) + 0x564))
    {
        AnimationDocumentView **slot = &reinterpret_cast<AnimationDocumentSlotsView *>(
            g_AnimationManager)->documents[7];
        if (*slot)
        {
            DestroyAnimationDocumentContents(*slot);
            operator delete(*slot);
            *slot = 0;
        }
    }
    else
    {
        MarkDocumentVms(reinterpret_cast<AnimationVmRemovalManagerView *>(
            g_AnimationManager), document);
    }
    if (playerData)
    {
        free(playerData);
        playerData = 0;
    }
}
