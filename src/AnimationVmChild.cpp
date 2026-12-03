#include "AnimationVmChild.hpp"

static __forceinline CreatedAnimationVmView *ResolveRoot(AnimationVmId &id)
{
    AnimationVmView *vm = FindAnimationVm(g_AnimationManager, id);
    if (!vm)
        id.value = 0;
    return reinterpret_cast<CreatedAnimationVmView *>(vm);
}

CreatedAnimationVmView *__stdcall FindAnimationVmChildByScript(CreatedAnimationVmView *root, int script)
{
    for (CreatedAnimationLinkView *link = &root->childLink; link; link = link->next)
    {
        CreatedAnimationVmView *vm = link->vm;
        if (vm->scriptIndex == script || (script == -1 && vm != root))
            return link->vm;
    }
    return 0;
}

AnimationVmId __stdcall FindAnimationVmIdByScript(AnimationVmId &root, int script)
{
    CreatedAnimationVmView *vm = ResolveRoot(root);
    for (CreatedAnimationLinkView *link = &vm->childLink; link; link = link->next)
    {
        CreatedAnimationVmView *candidate = link->vm;
        if (candidate->scriptIndex == script || script == -1)
            return link->vm->id;
    }
    return 0;
}

CreatedAnimationVmView *__stdcall ResolveAnimationVmChildByScript(AnimationVmId &root, int script)
{
    return FindAnimationVmChildByScript(ResolveRoot(root), script);
}
