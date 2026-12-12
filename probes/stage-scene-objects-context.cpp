#include "StageSceneObjects.hpp"
#include "AnimationVmDraw.hpp"

extern "C" int __stdcall StageSceneObjectsProbe(int operation, StageScriptView *stage,
    const StageSceneObjectView *object, const CameraVector *offset, float distanceSquared,
    StageOverlayCameraView *camera, int layer)
{
    if (operation == 0) return CullStageSceneObject(object, offset, distanceSquared, camera);
    if (operation == 1) return DrawStageSceneLayer(stage, layer);
    camera->view.Apply();
    return 0;
}
