#include "AnimationDocumentLifetime.hpp"
#include <new>

int ProcessAnimationDocumentQueue()
{
    AnimationDocumentSlotsView *manager =
        reinterpret_cast<AnimationDocumentSlotsView *>(g_AnimationManager);
    unsigned int index = 0;
    AnimationDocumentView *volatile *slot = manager->documents;
    for (; index < 32; ++index, ++slot)
    {
        AnimationDocumentView *file = *slot;
        if (file)
        {
            if (file->pendingDestroy)
            {
                if (static_cast<int>(index) >= 0 && index < 32)
                {
                    DestroyAnimationDocumentContents(file);
                    ::operator delete(*slot);
                    *slot = 0;
                }
                // Preserve the native reload, not a write through the old file.
                // This can fault when the slot is still clear.
                (*slot)->pendingDestroy = 0;
            }
            else if (file->busy)
                return AdvanceAnimationDocument(manager->documents[index]) ? 0 : -1;
        }
    }
    return 0;
}
