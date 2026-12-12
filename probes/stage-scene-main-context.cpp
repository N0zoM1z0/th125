#include "StageSceneCamera.hpp"
#include "RuntimeCameraFlat.hpp"
#include "StageTween.hpp"

int __stdcall DrawStageSceneStorage(StageScriptView *self);

extern "C" int __stdcall StageSceneMainProbe(int operation, StageScriptView *self,
    MainRuntimeView *runtime, RuntimeCameraView *camera, StageTimerView *timer, int index)
{
    switch (operation)
    {
    case 0: return DrawStageSceneStorage(self);
    case 1: return DrawStageSceneOverlay(self);
    case 2: SelectStageRuntimeCamera(runtime, index); break;
    case 3: return DisableStageRuntimeFog(runtime);
    case 4: ApplyFlatCamera(camera); break;
    case 5: SetStageTimer(timer, index); break;
    }
    return 1;
}
