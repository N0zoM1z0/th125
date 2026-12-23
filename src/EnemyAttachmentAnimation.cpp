#include "EnemyAttachmentAnimation.hpp"
#include "MainRuntime.hpp"

AnimationVmId __stdcall CreateEnemyAttachmentAnimation(AnimationDocumentView *document,
    int script, int layer)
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
    CameraVector origin;
    origin.x = 0.0f;
    origin.y = 0.0f;
    origin.z = 0.0f;
    vm->position = origin;
    InitializeDocumentAnimation(vm, document, script);
    AnimationVmId id;
    id = PrependActiveAnimation(vm);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    return id;
}
