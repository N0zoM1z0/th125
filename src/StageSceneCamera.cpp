#include "StageSceneRenderState.hpp"
#include "StageSceneCamera.hpp"
#include "RuntimeCameraFlat.hpp"

void __stdcall SelectStageRuntimeCamera(MainRuntimeView *self, int index)
{
    StageOverlayRuntimeView &runtime = *reinterpret_cast<StageOverlayRuntimeView *>(self);
    runtime.activeCamera = &runtime.cameras[index].view;
    ApplyFlatCamera(&runtime.cameras[index].view);
    static_cast<IDirect3DDevice9 *>(self->d3dDevice)->SetViewport(&runtime.activeCamera->viewport);
    runtime.activeCameraIndex = index;
}

HRESULT __stdcall DisableStageRuntimeFog(MainRuntimeView *self)
{
    StageOverlayRuntimeView &runtime = *reinterpret_cast<StageOverlayRuntimeView *>(self);
    if (runtime.fogEnabled)
    {
        Batch()->Flush();
        runtime.fogEnabled = 0;
        return static_cast<IDirect3DDevice9 *>(self->d3dDevice)->SetRenderState(D3DRS_FOGENABLE, FALSE);
    }
    return 0;
}
