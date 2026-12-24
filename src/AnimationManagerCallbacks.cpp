#include "AnimationManagerConstruct.hpp"
#include "StageSceneRenderState.hpp"
#include "RuntimeCameraFlat.hpp"
#include "SceneLifecycle.hpp"

// Task entries registered by the animation manager constructor. Each draw task
// renders one layer, some of them after changing the camera or render state.
namespace
{
struct SceneGateView
{
    unsigned int held : 1;
    unsigned int paused : 1;
    unsigned int locked : 1;
};
__forceinline void SelectLayerCamera(int index)
{
    Runtime().activeCamera = &Runtime().cameras[index].view;
    ApplyFlatCamera(&Runtime().cameras[index].view);
    Device()->SetViewport(&Runtime().activeCamera->viewport);
    Runtime().activeCameraIndex = index;
}
__forceinline int DrawLayer(void *manager, int layer)
{
    return DrawSceneAnimationLayer(static_cast<AnimationManagerView *>(manager), layer);
}
}

int __fastcall AnimationManagerTickActive(void *manager)
{
    if (g_SceneController)
    {
        const SceneGateView &gate = reinterpret_cast<const SceneGateView &>(g_SceneController->flags);
        if ((gate.held | gate.locked) && gate.paused) return 1;
    }
    return static_cast<AnimationVmRemovalManagerView *>(manager)->UpdateActive();
}

int __fastcall AnimationManagerTickSecondary(void *manager)
{
    return static_cast<AnimationVmRemovalManagerView *>(manager)->UpdateSecondary();
}

int __fastcall AnimationManagerDraw00(void *manager)
{
    return DrawLayer(manager, 0);
}

int __fastcall AnimationManagerDraw01(void *manager)
{
    return DrawLayer(manager, 1);
}

int __fastcall AnimationManagerDraw02(void *manager)
{
    return DrawLayer(manager, 2);
}

int __fastcall AnimationManagerDraw03(void *manager)
{
    return DrawLayer(manager, 3);
}

int __fastcall AnimationManagerDraw04(void *manager)
{
    SelectLayerCamera(2);
    Fog(FALSE);
    return DrawLayer(manager, 4);
}

int __fastcall AnimationManagerDraw05(void *manager)
{
    return DrawLayer(manager, 5);
}

int __fastcall AnimationManagerDraw06(void *manager)
{
    return DrawLayer(manager, 6);
}

int __fastcall AnimationManagerDraw07(void *manager)
{
    return DrawLayer(manager, 7);
}

int __fastcall AnimationManagerDraw08(void *manager)
{
    return DrawLayer(manager, 8);
}

int __fastcall AnimationManagerDraw09(void *manager)
{
    return DrawLayer(manager, 9);
}

int __fastcall AnimationManagerDraw10(void *manager)
{
    return DrawLayer(manager, 10);
}

int __fastcall AnimationManagerDraw11(void *manager)
{
    return DrawLayer(manager, 11);
}

int __fastcall AnimationManagerDraw12(void *manager)
{
    return DrawLayer(manager, 12);
}

int __fastcall AnimationManagerDraw13(void *manager)
{
    return DrawLayer(manager, 13);
}

int __fastcall AnimationManagerDraw14(void *manager)
{
    return DrawLayer(manager, 14);
}

int __fastcall AnimationManagerDraw15(void *manager)
{
    return DrawLayer(manager, 15);
}

int __fastcall AnimationManagerDraw16(void *manager)
{
    return DrawLayer(manager, 16);
}

int __fastcall AnimationManagerDraw17(void *manager)
{
    return DrawLayer(manager, 17);
}

int __fastcall AnimationManagerDraw18(void *manager)
{
    return DrawLayer(manager, 18);
}

int __fastcall AnimationManagerDraw19(void *manager)
{
    return DrawLayer(manager, 19);
}

int __fastcall AnimationManagerDraw20(void *manager)
{
    AnimationVmRemovalManagerView *animations =
        reinterpret_cast<AnimationVmRemovalManagerView *>(g_AnimationManager);
    Runtime().cameras[2].view.scaleX = 0.0f;
    Runtime().cameras[2].view.scaleY = 0.0f;
    animations->drawOffsetX = 0.0f;
    animations->drawOffsetY = 0.0f;
    return DrawLayer(manager, 20);
}

int __fastcall AnimationManagerDraw21(void *manager)
{
    SelectLayerCamera(1);
    State(D3DRS_ZWRITEENABLE, FALSE);
    State(D3DRS_ZFUNC, D3DCMP_ALWAYS);
    return DrawLayer(manager, 21);
}

int __fastcall AnimationManagerDraw22(void *manager)
{
    return DrawLayer(manager, 22);
}

int __fastcall AnimationManagerDraw23(void *manager)
{
    return DrawLayer(manager, 23);
}

int __fastcall AnimationManagerDraw24(void *manager)
{
    SelectLayerCamera(0);
    int result = DrawLayer(manager, 24);
    SelectLayerCamera(1);
    return result;
}

int __fastcall AnimationManagerDraw25(void *manager)
{
    return DrawLayer(manager, 25);
}

int __fastcall AnimationManagerDraw26(void *manager)
{
    return DrawLayer(manager, 26);
}

int __fastcall AnimationManagerDraw31(void *manager)
{
    SelectLayerCamera(1);
    return DrawLayer(manager, 31);
}

int __fastcall AnimationManagerDraw32(void *manager)
{
    SelectLayerCamera(0);
    int result = DrawLayer(manager, 32);
    SelectLayerCamera(1);
    return result;
}
