#include "AnimationManagerConstruct.hpp"
#include "MainRuntime.hpp"
#include <string.h>

static __forceinline CallbackTaskView *MakeAnimationTask(TaskCallback callback,
    AnimationVmRemovalManagerView *manager)
{
    CallbackTaskView *task = new CallbackTaskView;
    task->flags.value |= 3;
    task->callback = callback;
    task->initialize = 0;
    task->remove = 0;
    task->context = manager;
    return task;
}

AnimationVmRemovalManagerView::AnimationVmRemovalManagerView()
{
    memset(this, 0, sizeof(*this));
    g_AnimationQuad[0].rhw = g_AnimationQuad[1].rhw =
        g_AnimationQuad[2].rhw = g_AnimationQuad[3].rhw = 1.0f;
    g_AnimationQuad[0].u = 0.0f; g_AnimationQuad[0].v = 0.0f;
    g_AnimationQuad[1].u = 1.0f; g_AnimationQuad[1].v = 0.0f;
    g_AnimationQuad[2].u = 0.0f; g_AnimationQuad[2].v = 1.0f;
    g_AnimationQuad[3].u = 1.0f; g_AnimationQuad[3].v = 1.0f;
    g_AnimationColoredQuad[0].rhw = g_AnimationColoredQuad[1].rhw =
        g_AnimationColoredQuad[2].rhw = g_AnimationColoredQuad[3].rhw = 1.0f;
    g_AnimationColoredQuad[0].u = 0.0f; g_AnimationColoredQuad[0].v = 0.0f;
    g_AnimationColoredQuad[1].u = 1.0f; g_AnimationColoredQuad[1].v = 0.0f;
    g_AnimationColoredQuad[2].u = 0.0f; g_AnimationColoredQuad[2].v = 1.0f;
    g_AnimationColoredQuad[3].u = 1.0f; g_AnimationColoredQuad[3].v = 1.0f;
    drawCache.index = 0;
    drawCache.value = 0;
    drawCache.states[0] = 0;
    drawCache.states[1] = 0;
    drawCache.mode = 1;
    drawCache.states[2] = 0;
    drawCache.states[4] = 0xff;
    drawCache.states[3] = 0;
    for (int i = 0; i < 4; ++i) bindings[i].id = -1;
    for (int i = 0; i < 4096; ++i) ResetCreatedAnimationVm(&slots[i]);

    RegisterTickTask(MakeAnimationTask(AnimationManagerTickActive, this), 29);
    RegisterTickTask(MakeAnimationTask(AnimationManagerTickSecondary, this), 8);
    RegisterDrawTask(MakeAnimationTask(AnimationManagerDraw00, this), 4);
    RegisterDrawTask(MakeAnimationTask(AnimationManagerDraw01, this), 6);
    RegisterDrawTask(MakeAnimationTask(AnimationManagerDraw02, this), 8);
    RegisterDrawTask(MakeAnimationTask(AnimationManagerDraw03, this), 9);
    RegisterDrawTask(MakeAnimationTask(AnimationManagerDraw04, this), 11);
    RegisterDrawTask(MakeAnimationTask(AnimationManagerDraw05, this), 13);
    RegisterDrawTask(MakeAnimationTask(AnimationManagerDraw06, this), 16);
    RegisterDrawTask(MakeAnimationTask(AnimationManagerDraw07, this), 17);
    RegisterDrawTask(MakeAnimationTask(AnimationManagerDraw08, this), 18);
    RegisterDrawTask(MakeAnimationTask(AnimationManagerDraw09, this), 19);
    RegisterDrawTask(MakeAnimationTask(AnimationManagerDraw10, this), 20);
    RegisterDrawTask(MakeAnimationTask(AnimationManagerDraw11, this), 23);
    RegisterDrawTask(MakeAnimationTask(AnimationManagerDraw12, this), 25);
    RegisterDrawTask(MakeAnimationTask(AnimationManagerDraw13, this), 26);
    RegisterDrawTask(MakeAnimationTask(AnimationManagerDraw14, this), 28);
    RegisterDrawTask(MakeAnimationTask(AnimationManagerDraw15, this), 30);
    RegisterDrawTask(MakeAnimationTask(AnimationManagerDraw16, this), 35);
    RegisterDrawTask(MakeAnimationTask(AnimationManagerDraw17, this), 37);
    RegisterDrawTask(MakeAnimationTask(AnimationManagerDraw18, this), 39);
    RegisterDrawTask(MakeAnimationTask(AnimationManagerDraw19, this), 42);
    RegisterDrawTask(MakeAnimationTask(AnimationManagerDraw20, this), 43);
    RegisterDrawTask(MakeAnimationTask(AnimationManagerDraw23, this), 54);
    RegisterDrawTask(MakeAnimationTask(AnimationManagerDraw25, this), 66);
    RegisterDrawTask(MakeAnimationTask(AnimationManagerDraw26, this), 67);
    RegisterDrawTask(MakeAnimationTask(AnimationManagerDraw22, this), 53);
    RegisterDrawTask(MakeAnimationTask(AnimationManagerDraw21, this), 52);
    RegisterDrawTask(MakeAnimationTask(AnimationManagerDraw24, this), 55);
    RegisterDrawTask(MakeAnimationTask(AnimationManagerDraw31, this), 69);
    RegisterDrawTask(MakeAnimationTask(AnimationManagerDraw32, this), 68);
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetVertexShader(0);
}
