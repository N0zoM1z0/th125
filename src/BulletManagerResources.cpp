#include "AnimationDocumentLifetime.hpp"
#include "ErrorLog.hpp"
#include <new>

extern const char g_LaserAnimationFile[], g_LaserAnimationLoadError[];

int LoadBulletManagerResources()
{
    if (!LoadAnimationDocumentSlot(6, g_LaserAnimationFile))
    {
        AppendLog(&g_RuntimeLog.buffer, g_LaserAnimationLoadError);
        return -1;
    }
    return 0;
}

int ReleaseBulletManagerResources()
{
    AnimationDocumentView **slot =
        &reinterpret_cast<AnimationDocumentSlotsView *>(g_AnimationManager)->documents[6];
    AnimationDocumentView *document = *slot;
    if (document)
    {
        DestroyAnimationDocumentContents(document);
        ::operator delete(*slot);
        *slot = 0;
    }
    return 0;
}
