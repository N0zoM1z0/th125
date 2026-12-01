#include "AnimationCreation.hpp"
#include "MainRuntime.hpp"

int *__stdcall CreateDocumentAnimation(AnimationDocumentView *document, int *id,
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
        CameraVector origin = {0.0f, 0.0f, 0.0f};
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

    int registeredId;
    if ((flags & 4) && (flags & 2))
    {
        int value = *PrependSecondaryAnimation(&registeredId, vm);
        vm->flags2 &= ~0xc0u;
        *id = value;
    }
    else if (flags & 4)
    {
        int value = *AppendSecondaryAnimation(&registeredId, vm);
        vm->flags2 &= ~0xc0u;
        *id = value;
    }
    else if (flags & 2)
        *id = *PrependActiveAnimation(&registeredId, vm);
    else *id = *AppendActiveAnimation(&registeredId, vm);

    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    return id;
}
