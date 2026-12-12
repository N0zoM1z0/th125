#include "StageSceneOverlay.hpp"
#include "SceneAnimationLayer.hpp"
#include "StageTimerAdd.hpp"
#include "AnimationBatchRendering.hpp"

extern "C" int __stdcall StageSceneOverlayProbe(int operation, StageScriptView *self,
    AnimationManagerView *renderer, RuntimeCameraView *camera,
    StageTimerView *timer, int layer, float amount)
{
    switch (operation)
    {
    case 0: return DrawStageSceneOverlay(self);
    case 1: return DrawSceneAnimationLayer(renderer, layer);
    case 2: camera->Apply(); break;
    case 3: return AddStageTimer(timer, amount);
    case 4: reinterpret_cast<AnimationDrawBatchView *>(renderer)->Flush(); break;
    }
    return 1;
}
