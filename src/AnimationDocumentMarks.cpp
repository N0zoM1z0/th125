#include "AnimationDocumentMarks.hpp"

void __stdcall MarkDocumentVms(AnimationVmRemovalManagerView *manager,
    AnimationDocumentView *document)
{
    for (CreatedAnimationLinkView *node = manager->activeHead; node; )
    {
        CreatedAnimationLinkView *next = node->next;
        CreatedAnimationVmView *vm = node->vm;
        if (vm->document == document) vm->flags |= 0x20000000;
        node = next;
    }
    for (CreatedAnimationLinkView *node = manager->secondaryHead; node; )
    {
        CreatedAnimationLinkView *next = node->next;
        CreatedAnimationVmView *vm = node->vm;
        if (vm->document == document) vm->flags |= 0x20000000;
        node = next;
    }
}
