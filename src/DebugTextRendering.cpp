#include "DebugTextRendering.hpp"
#include "RuntimeCamera.hpp"
#include "AnimationBatchRendering.hpp"
#include "MainRuntime.hpp"

inline void SelectRuntimeCamera(RuntimeCameraView *camera, int mode)
{
    g_CurrentRuntimeCamera = camera;
    camera->Apply();
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetViewport(&g_CurrentRuntimeCamera->viewport);
    g_RuntimeCameraMode = mode;
}

int __stdcall RenderDebugTextPass(DebugTextManagerView *manager, int pass)
{
    int cameraMode = 1;
    DebugTextEntryView *entry = manager->entries;
    for (int index = 0; index < manager->count; ++index, ++entry)
    {
        if (entry->unknown134 == static_cast<unsigned int>(pass))
        {
            if (cameraMode != entry->unknown128)
            {
                cameraMode = entry->unknown128;
                reinterpret_cast<AnimationDrawBatchView *>(g_AnimationManager)->Flush();
                if (cameraMode)
                    SelectRuntimeCamera(&g_RuntimeCamera3D, 0);
                else
                    SelectRuntimeCamera(&g_RuntimeCamera2D, 1);
            }
            RenderDebugTextEntry(manager, entry);
        }
    }
    if (cameraMode)
    {
        reinterpret_cast<AnimationDrawBatchView *>(g_AnimationManager)->Flush();
        SelectRuntimeCamera(&g_RuntimeCamera2D, 1);
    }
    return 1;
}
