#include "StageSceneRenderState.hpp"

// Complete overlay pass, including the fade transition and restoration of
// render state after the stage's foreground layers.
int __stdcall DrawStageSceneOverlay(StageScriptView *self)
{
    StageOverlayView *overlay = reinterpret_cast<StageOverlayView *>(self);
    if (self->flags & 8) return 1;
    if (!(self->flags & 4) || self->delay.current < 60)
    {
        CopyCamera(overlay);
        Fog(FALSE);
        State(D3DRS_ZWRITEENABLE, FALSE);
        State(D3DRS_ZFUNC, D3DCMP_ALWAYS);
        DrawSceneAnimationLayer(g_AnimationManager, 27);
        State(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
        DrawSceneAnimationLayer(g_AnimationManager, 28);
        State(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
        State(D3DRS_FOGCOLOR, overlay->camera.fogColor);
        State(D3DRS_FOGSTART, FloatBits(overlay->camera.fogStart));
        State(D3DRS_FOGEND, FloatBits(overlay->camera.fogEnd));
    }
    if ((self->flags & 4) && self->delay.current >= 30)
        reinterpret_cast<unsigned char *>(&overlay->tint)[3] = 0;
    if (self->flags & 1)
    {
        State(D3DRS_ZWRITEENABLE, FALSE);
        Fog(TRUE);
        DrawStageSceneLayer(self, 8);
        DrawStageSceneLayer(self, 9);
        DrawStageSceneLayer(self, 10);
        DrawStageSceneLayer(self, 11);
        Batch()->Flush();
    }
    AnimationManagerView *renderer = g_AnimationManager;
    RestoreTint(overlay, renderer);
    if (self->delay.current > 0)
    {
        AddStageTimer(&self->delay, -1.0f);
        if (self->delay.current <= 0)
        {
            reinterpret_cast<unsigned char *>(&overlay->tint)[3] = 0xff;
            if (self->flags & 2) self->flags |= 8;
            self->flags &= ~6u;
            overlay->tint = 0x00ffffff;
        }
    }
    reinterpret_cast<AnimationDrawBatchView *>(renderer)->Flush();
    Device()->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
    State(D3DRS_ZFUNC, D3DCMP_ALWAYS);
    Fog(FALSE);
    return 1;
}
