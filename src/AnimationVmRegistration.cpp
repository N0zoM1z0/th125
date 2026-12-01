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

static inline int *RegisterAnimation(int *id, CreatedAnimationVmView *vm,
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
            if (node->next)
            {
                first->next = node->next;
                node->next->previous = first;
            }
            node->next = first;
            first->previous = node;
        }
        *head = node;
    }
    else
    {
        if (!*head) *head = node;
        else
        {
            CreatedAnimationLinkView *last = *tail;
            if (last->next)
            {
                node->next = last->next;
                last->next->previous = node;
            }
            last->next = node;
            node->previous = last;
        }
        *tail = node;
    }
    ++manager->nextId;
    if (!manager->nextId) ++manager->nextId;
    vm->id = manager->nextId;
    *id = manager->nextId;
    return id;
}

int *__stdcall AppendActiveAnimation(int *id, CreatedAnimationVmView *vm)
{
    return RegisterAnimation(id, vm, false, false);
}

int *__stdcall PrependActiveAnimation(int *id, CreatedAnimationVmView *vm)
{
    return RegisterAnimation(id, vm, false, true);
}

int *__stdcall AppendSecondaryAnimation(int *id, CreatedAnimationVmView *vm)
{
    return RegisterAnimation(id, vm, true, false);
}

int *__stdcall PrependSecondaryAnimation(int *id, CreatedAnimationVmView *vm)
{
    return RegisterAnimation(id, vm, true, true);
}
