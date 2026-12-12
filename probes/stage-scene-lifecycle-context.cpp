#include "StageSceneLifecycle.hpp"

extern "C" int __stdcall StageSceneLifecycleProbe(StageScriptView *self, const char *name)
{
    return InitializeStageSceneStorage(self, name);
}
