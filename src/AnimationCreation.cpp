#include "AnimationCreation.hpp"
#include "MainRuntime.hpp"

AnimationVmId __stdcall CreateDocumentAnimation(AnimationDocumentView *document,
    int script, int layer, unsigned int flags, const CameraVector *position)
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    ++reinterpret_cast<AnimationCreationDocumentView *>(document)->creationCount;
    CreatedAnimationVmView *vm = AllocateAnimationVm();
    if (layer >= 0) vm->layer = layer;
    vm->flags2 |= 2;
    if (!position && !(flags & 8))
    {
        CameraVector origin;
        origin.x = 0.0f;
        origin.y = 0.0f;
        origin.z = 0.0f;
        vm->position = origin;
    }
    else if (flags & 1)
    {
        vm->position.x = position->x + 128.0 + 192.0;
        vm->position.y = position->y + 16.0;
        vm->position.z = position->z;
    }
    else vm->position = *position;

    if (!(flags & 8)) InitializeDocumentAnimation(vm, document, script);
    else InitializePositionedDocumentAnimation(vm, document, script, position);

    AnimationVmId id;
    if ((flags & 4) && (flags & 2))
    {
        id = PrependSecondaryAnimation(vm);
        vm->flags2 &= ~0xc0u;
    }
    else if (flags & 4)
    {
        id = AppendSecondaryAnimation(vm);
        vm->flags2 &= ~0xc0u;
    }
    else if (flags & 2)
        id = PrependActiveAnimation(vm);
    else id = AppendActiveAnimation(vm);

    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    return id;
}

// The script interpreter's child variant: inherits the parent's layer, starts at
// the origin and links itself after the parent's existing children.
AnimationVmId __stdcall CreateChildDocumentAnimation(AnimationDocumentView *document,
    int script, CreatedAnimationVmView *parent, unsigned int flags)
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    ++reinterpret_cast<AnimationCreationDocumentView *>(document)->creationCount;
    CreatedAnimationVmView *vm = AllocateAnimationVm();
    vm->layer = parent->layer;
    vm->flags2 |= 2;
    CameraVector origin;
    origin.x = 0.0f;
    origin.y = 0.0f;
    origin.z = 0.0f;
    vm->position = origin;
    InitializeDocumentAnimation(vm, document, script);
    vm->parent = parent;

    AnimationVmId id;
    if ((flags & 4) && (flags & 2)) id = PrependSecondaryAnimation(vm);
    else if (flags & 4) id = AppendSecondaryAnimation(vm);
    else if (flags & 2) id = PrependActiveAnimation(vm);
    else id = AppendActiveAnimation(vm);
    parent->childLink.InsertAfter(&vm->childLink);

    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    return id;
}

// A child that starts where its parent is drawn and joins the active list unlinked.
AnimationVmId __stdcall CreatePlacedChildDocumentAnimation(AnimationDocumentView *document,
    int script, CreatedAnimationVmView *parent)
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    ++reinterpret_cast<AnimationCreationDocumentView *>(document)->creationCount;
    CreatedAnimationVmView *vm = AllocateAnimationVm();
    vm->layer = parent->layer;
    vm->flags2 |= 2;
    vm->position = parent->position;
    InitializeDocumentAnimation(vm, document, script);
    vm->rotation = parent->rotation;
    vm->position2 = parent->origin;

    AnimationVmId id = AppendActiveAnimation(vm);

    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    return id;
}

// A document VM on the secondary list, at the origin with the default layer.
AnimationVmId __stdcall CreateSecondaryDocumentAnimation(AnimationDocumentView *document, int script)
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    ++reinterpret_cast<AnimationCreationDocumentView *>(document)->creationCount;
    CreatedAnimationVmView *vm = AllocateAnimationVm();
    CameraVector origin;
    origin.x = 0.0f;
    origin.y = 0.0f;
    origin.z = 0.0f;
    vm->flags2 |= 2;
    vm->position = origin;
    InitializeDocumentAnimation(vm, document, script);
    AnimationVmId id;
    id = AppendSecondaryAnimation(vm);
    vm->flags2 &= ~0xc0u;
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    return id;
}
