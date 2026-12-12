#include "StageSceneLifecycle.hpp"
#include "SceneLifecycle.hpp"

int __stdcall UpdateStageSceneStorage(StageScriptView *self);
int __stdcall DrawStageSceneStorage(StageScriptView *self);

int __fastcall StageSceneTickCallback(void *context)
{
    unsigned int flags = g_SceneController->flags;
    if ((flags & 1) || (flags & 4) || (flags & 2))
        return 1;
    return UpdateStageSceneStorage(static_cast<StageScriptView *>(context));
}

int __fastcall StageSceneDrawCallback(void *context)
{
    return DrawStageSceneStorage(static_cast<StageScriptView *>(context));
}

int __fastcall StageSceneOverlayCallback(void *context)
{
    return DrawStageSceneOverlay(static_cast<StageScriptView *>(context));
}
