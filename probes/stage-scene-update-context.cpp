#include "StageScript.hpp"
#include "StageSceneLoad.hpp"

int __stdcall UpdateStageSceneStorage(StageScriptView *self);
int __fastcall StageSceneTickCallback(void *context)
{
    return UpdateStageSceneStorage(static_cast<StageScriptView *>(context));
}
extern "C" int __stdcall StageSceneUpdateProbe(StageScriptView *self, const char *name)
{
    if (name) return LoadStageSceneStorage(self, name);
    return StageSceneTickCallback(self);
}
