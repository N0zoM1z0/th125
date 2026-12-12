#include "StageSceneRenderState.hpp"
#include "StageSceneCamera.hpp"
#include "StageTween.hpp"
#include "SceneMessage.hpp"

namespace
{
__forceinline void ApplyStagePerspective()
{
    Runtime().activeCamera = &Runtime().cameras[2].view;
    Runtime().cameras[2].view.Apply();
    Device()->SetViewport(&Runtime().activeCamera->viewport);
    Runtime().activeCameraIndex = 2;
}
__forceinline CreatedAnimationVmView *StageScriptVms(StageScriptView *self)
{
    return reinterpret_cast<CreatedAnimationVmView *>(
        reinterpret_cast<unsigned char *>(self) + 0x1cc);
}
}

// Main stage draw pass: prepare the stage camera and render target,
// handle transition tint, draw the eight script VMs and layers zero
// through seven, and restore the depth and color state.
int __stdcall DrawStageSceneStorage(StageScriptView *self)
{
    StageOverlayView *stage = reinterpret_cast<StageOverlayView *>(self);
    if (self->flags & 8) return 1;
    if (!(self->flags & 4) || self->delay.current < 60)
    {
        CopyCamera(stage);
        State(D3DRS_ZWRITEENABLE, TRUE);
        State(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
        State(D3DRS_FOGCOLOR, stage->camera.fogColor);
        State(D3DRS_FOGSTART, FloatBits(stage->camera.fogStart));
        State(D3DRS_FOGEND, FloatBits(stage->camera.fogEnd));
        const D3DVIEWPORT9 &viewport = Runtime().cameras[2].view.viewport;
        if ((self->flags & 4) && stage->fadeAge < 34)
        {
            __declspec(align(8)) D3DRECT rect = {viewport.X, viewport.Y, viewport.X + viewport.Width,
                viewport.Y + viewport.Height};
            Device()->Clear(1, &rect, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0, 1.0f, 0);
        }
        else
        {
            __declspec(align(8)) D3DRECT rect = {viewport.X, viewport.Y, viewport.X + viewport.Width,
                viewport.Y + viewport.Height};
            Device()->Clear(1, &rect, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER,
                stage->camera.fogColor, 1.0f, 0);
        }
    }
    if (self->flags & 4)
    {
        if (self->delay.current < 30)
        {
            StartSceneMessage(3, 30, 0, 0, 11);
            self->flags |= 1;
            SetStageTimer(&self->delay, 1);
        }
        else
        {
            reinterpret_cast<unsigned char *>(&stage->tint)[3] = 0;
            self->flags &= ~1u;
        }
    }
    AnimationManagerView *renderer = g_AnimationManager;
    if (reinterpret_cast<const unsigned char *>(&stage->tint)[3])
    {
        StageOverlayTintView *tint = reinterpret_cast<StageOverlayTintView *>(renderer);
        unsigned int color = stage->tint;
        tint->enabled = 1;
        tint->tint = color;
        reinterpret_cast<unsigned char *>(&stage->tint)[3] = 0;
    }
    memset(&stage->drawOffset, 0, sizeof(stage->drawOffset));
    if (self->flags & 1)
    {
        if (StageScriptVms(self)[0].sprite)
        {
            SelectStageRuntimeCamera(&g_MainRuntime, 2);
            DisableStageRuntimeFog(&g_MainRuntime);
            Batch()->Flush();
            State(D3DRS_ZWRITEENABLE, FALSE);
            CreatedAnimationVmView *vm = StageScriptVms(self);
            int remaining = 8;
            do
            {
                if (vm->sprite) RenderAnimationVm(vm, g_AnimationManager);
                ++vm;
            } while (--remaining);
            State(D3DRS_ZWRITEENABLE, TRUE);
            ApplyStagePerspective();
        }
        Fog(TRUE);
        DrawStageSceneLayer(self, 0); DrawStageSceneLayer(self, 1);
        DrawStageSceneLayer(self, 2); DrawStageSceneLayer(self, 3);
        DrawStageSceneLayer(self, 4); DrawStageSceneLayer(self, 5);
        DrawStageSceneLayer(self, 6); DrawStageSceneLayer(self, 7);
        Batch()->Flush();
        unsigned int count = stage->drawCount;
        renderer = g_AnimationManager;
        if (count) stage->drawCount = count + 1;
    }
    RestoreTint(stage, renderer);
    reinterpret_cast<AnimationDrawBatchView *>(renderer)->Flush();
    Device()->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
    State(D3DRS_ZFUNC, D3DCMP_ALWAYS);
    return 1;
}
