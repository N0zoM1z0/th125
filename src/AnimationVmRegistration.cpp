#include "AnimationCreation.hpp"
#include "AnimationRuntime.hpp"

struct AnimationRegistrationManagerView
{
    unsigned char unknown000[0x88d6c0];
    CreatedAnimationLinkView *activeHead, *activeTail;
    CreatedAnimationLinkView *secondaryHead, *secondaryTail;
    unsigned char unknown88d6d0[0x89730c - 0x88d6d0];
    unsigned int nextId;
};

typedef char AnimationRegistrationCounterOffset[(offsetof(AnimationRegistrationManagerView, nextId) == 0x89730c) ? 1 : -1];

static __forceinline AnimationVmId IdentifyAnimation(AnimationRegistrationManagerView *manager,
    CreatedAnimationVmView *vm)
{
    ++manager->nextId;
    if (!manager->nextId) ++manager->nextId;
    vm->id = manager->nextId;
    return AnimationVmId(manager->nextId);
}

static inline AnimationVmId RegisterAnimation(CreatedAnimationVmView *vm,
    bool secondary, bool prepend)
{
    AnimationRegistrationManagerView *manager =
        reinterpret_cast<AnimationRegistrationManagerView *>(g_AnimationManager);
    CreatedAnimationLinkView *node = &vm->link;
    node->vm = vm;
    node->next = 0;
    node->previous = 0;
    CreatedAnimationLinkView **head = secondary ? &manager->secondaryHead : &manager->activeHead;
    CreatedAnimationLinkView **tail = secondary ? &manager->secondaryTail : &manager->activeTail;
    if (prepend)
    {
        CreatedAnimationLinkView *first = *head;
        if (!first) *tail = node;
        else
        {
            node->InsertAfter(first);
        }
        *head = node;
    }
    else
    {
        if (!*head) *head = node;
        else
        {
            CreatedAnimationLinkView *last = *tail;
            last->InsertAfter(node);
        }
        *tail = node;
    }
    return IdentifyAnimation(manager, vm);
}

AnimationVmId __stdcall AppendActiveAnimation(CreatedAnimationVmView *vm)
{
    return RegisterAnimation(vm, false, false);
}

AnimationVmId __stdcall PrependActiveAnimation(CreatedAnimationVmView *vm)
{
    return RegisterAnimation(vm, false, true);
}

AnimationVmId __stdcall AppendSecondaryAnimation(CreatedAnimationVmView *vm)
{
    return RegisterAnimation(vm, true, false);
}

AnimationVmId __stdcall PrependSecondaryAnimation(CreatedAnimationVmView *vm)
{
    return RegisterAnimation(vm, true, true);
}
