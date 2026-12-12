#include "RuntimeFramePacing.hpp"
#include "RuntimeCameraFlat.hpp"
#include "AnimationBatchRendering.hpp"
#include "CallbackTaskRuntime.hpp"
#include "RuntimeThread.hpp"
#include "StageSceneCamera.hpp"
#include "SceneClock.hpp"

void ResetAnimationBatchBuffers();

// Complete tick/draw scheduling path. Frame timing belongs to the supplied
// owner, while the graphics device and camera state belong to the runtime.
int __stdcall DispatchRuntimeFrame(RuntimeFramePacingView *self)
{
    reinterpret_cast<AnimationDrawBatchView *>(g_AnimationManager)->Flush();
    g_CurrentRuntimeCamera = &g_RuntimeCamera2D;
    ApplyFlatCamera(&g_RuntimeCamera2D);
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetViewport(
        &g_CurrentRuntimeCamera->viewport);
    g_RuntimeCameraMode = 1;
    int result = DispatchTickTasks(reinterpret_cast<CallbackTaskRuntimeView *>(g_CallbackTaskManager));
    if (result == 0)
    {
        reinterpret_cast<RuntimeThreadView *>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x7f0)->Stop();
        return 1;
    }
    if (result == -1)
    {
        reinterpret_cast<RuntimeThreadView *>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x7f0)->Stop();
        return 2;
    }

    ++self->drawCounter;
    if (reinterpret_cast<unsigned char *>(&g_MainRuntime)[0x1e6] + 1 <= self->drawCounter)
    {
        static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->BeginScene();
        ResetAnimationBatchBuffers();
        *reinterpret_cast<unsigned int *>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x990) = 0xff;
        DisableStageRuntimeFog(&g_MainRuntime);
        DispatchDrawTasks();
        reinterpret_cast<AnimationDrawBatchView *>(g_AnimationManager)->Flush();
        static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetTexture(0, 0);
        static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->EndScene();
        self->drawCounter = 0;
        PresentRuntimeFramePaced(self);
    }
    *reinterpret_cast<double *>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x9b8) =
        ReadSceneClock() - self->frameStart;
    return 0;
}
