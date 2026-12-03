#include "AnimationVmChild.hpp"

// The handle lookup followed by VM resolution at 0x41CBFF.
extern "C" AnimationVmView *__stdcall AnimationVmChildQueryProbe(AnimationVmId &root, int script)
{
    AnimationVmId child = FindAnimationVmIdByScript(root, script);
    return FindAnimationVm(g_AnimationManager, child);
}

// The fixed script selection and draw-bit clear at 0x42DA34.
extern "C" void __stdcall ClearSceneChildDrawProbe(AnimationVmId &root)
{
    ResolveAnimationVmChildByScript(root, 0x42)->flags &= ~2u;
}

// Script selection at 0x42EC47, before applying the scene update.
extern "C" CreatedAnimationVmView *__stdcall SelectSceneChildProbe(AnimationVmId &root)
{
    return ResolveAnimationVmChildByScript(root, 0x44);
}

// The direct script lookup and draw-bit set at 0x4482DF.
extern "C" void __stdcall SetChildDrawProbe(CreatedAnimationVmView *root, int script)
{
    FindAnimationVmChildByScript(root, script)->flags |= 2u;
}
