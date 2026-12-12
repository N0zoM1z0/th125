#include "AnimationDocumentLifetime.hpp"
#include "PlayerPhotoStorage.hpp"
#include "BestShotData.hpp"
#include <new>

namespace
{
__forceinline void ReleaseFrontDocument(int index)
{
    AnimationDocumentView **slot =
        &reinterpret_cast<AnimationDocumentSlotsView *>(g_AnimationManager)->documents[index];
    AnimationDocumentView *document = *slot;
    if (document)
    {
        DestroyAnimationDocumentContents(document);
        ::operator delete(*slot);
        *slot = 0;
    }
}
}

int ReleaseRuntimeFrontResources()
{
    ReleaseFrontDocument(5);
    ReleaseFrontDocument(6);
    OwnedPlayerPhoto *photo = reinterpret_cast<OwnedPlayerPhoto *>(g_PhotoCamera);
    if (photo)
        delete photo;
    ReleaseFrontDocument(30);
    return 0;
}
