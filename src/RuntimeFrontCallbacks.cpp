#include "RuntimeFront.hpp"
#include "RuntimeSceneState.hpp"
#include "RuntimeSurfaces.hpp"
#include "DebugTextOwnership.hpp"

void __stdcall StartRuntimeFrontOverlay(float width, float height);

int __stdcall UpdateRuntimeFront(RuntimeFrontView *front)
{
    if (front->flags & 2)
    {
        EnsureRuntimeSurfaces(&g_MainRuntime);
        *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x2b80) = 1;
        DebugTextOwnedStorage *text = reinterpret_cast<DebugTextOwnedStorage *>(g_DebugTextManager);
        text->tick->flags.value |= 2;
        text->draw->flags.value |= 2;
        text->overlay->flags.value |= 2;
        g_MainRuntime.flags &= ~0x2000u;
        RuntimeSceneState(&g_MainRuntime).next = 4;
        front->flags &= ~2u;
    }
    return 1;
}

int __stdcall DrawRuntimeFront(RuntimeFrontView *front)
{
    if (front->animationState == 1)
    {
        AnimationVmId id = CreateDocumentAnimation(front->animation, 0, 23, 0, 0);
        ++front->animationState;
        front->animationId = id;
    }
    if (front->overlayState == 1)
    {
        StartRuntimeFrontOverlay(480.0f, 392.0f);
        ++front->overlayState;
    }
    ++front->frame;
    return 1;
}

int __fastcall RuntimeFrontTickCallback(void *context)
{
    return UpdateRuntimeFront(static_cast<RuntimeFrontView *>(context));
}

int __fastcall RuntimeFrontDrawCallback(void *context)
{
    return DrawRuntimeFront(static_cast<RuntimeFrontView *>(context));
}
