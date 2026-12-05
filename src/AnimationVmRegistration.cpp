#include "AnimationCreation.hpp"
#include "AnimationRuntime.hpp"

struct AnimationRegistrationListView
{
    CreatedAnimationLinkView *head, *tail;

    __forceinline void Append(CreatedAnimationLinkView *node)
    {
        if (!head) head = node;
        else tail->InsertAfter(node);
        tail = node;
    }
    __forceinline void Prepend(CreatedAnimationLinkView *node)
    {
        if (!head) tail = node;
        else node->InsertAfter(head);
        head = node;
    }
};

struct AnimationRegistrationManagerView
{
    unsigned char unknown000[0x88d6c0];
    AnimationRegistrationListView active, secondary;
    unsigned char unknown88d6d0[0x89730c - 0x88d6d0];
    AnimationVmId nextId;
};

typedef char AnimationRegistrationActiveOffset[(offsetof(AnimationRegistrationManagerView, active) == 0x88d6c0) ? 1 : -1];
typedef char AnimationRegistrationSecondaryOffset[(offsetof(AnimationRegistrationManagerView, secondary) == 0x88d6c8) ? 1 : -1];
typedef char AnimationRegistrationCounterOffset[(offsetof(AnimationRegistrationManagerView, nextId) == 0x89730c) ? 1 : -1];

static __forceinline AnimationVmId IdentifyAnimation(AnimationRegistrationManagerView *manager,
    CreatedAnimationVmView *vm)
{
    ++manager->nextId;
    if (!manager->nextId) ++manager->nextId;
    vm->id = manager->nextId.value;
    return manager->nextId;
}

AnimationVmId __stdcall AppendActiveAnimation(CreatedAnimationVmView *vm)
{
    AnimationRegistrationManagerView *manager =
        reinterpret_cast<AnimationRegistrationManagerView *>(g_AnimationManager);
    CreatedAnimationLinkView *node = &vm->link;
    node->vm = vm;
    node->next = 0;
    node->previous = 0;
    manager->active.Append(node);
    return IdentifyAnimation(manager, vm);
}

AnimationVmId __stdcall PrependActiveAnimation(CreatedAnimationVmView *vm)
{
    AnimationRegistrationManagerView *manager =
        reinterpret_cast<AnimationRegistrationManagerView *>(g_AnimationManager);
    CreatedAnimationLinkView *node = &vm->link;
    node->vm = vm;
    node->next = 0;
    node->previous = 0;
    manager->active.Prepend(&vm->link);
    return IdentifyAnimation(manager, vm);
}

AnimationVmId __stdcall AppendSecondaryAnimation(CreatedAnimationVmView *vm)
{
    AnimationRegistrationManagerView *manager =
        reinterpret_cast<AnimationRegistrationManagerView *>(g_AnimationManager);
    CreatedAnimationLinkView *node = &vm->link;
    node->vm = vm;
    node->next = 0;
    node->previous = 0;
    manager->secondary.Append(node);
    return IdentifyAnimation(manager, vm);
}

AnimationVmId __stdcall PrependSecondaryAnimation(CreatedAnimationVmView *vm)
{
    AnimationRegistrationManagerView *manager =
        reinterpret_cast<AnimationRegistrationManagerView *>(g_AnimationManager);
    CreatedAnimationLinkView *node = &vm->link;
    node->vm = vm;
    node->next = 0;
    node->previous = 0;
    manager->secondary.Prepend(&vm->link);
    return IdentifyAnimation(manager, vm);
}
