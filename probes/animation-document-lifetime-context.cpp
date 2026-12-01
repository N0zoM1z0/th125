#include "AnimationDocumentLifetime.hpp"

extern "C" AnimationDocumentView *__stdcall AnimationDocumentLoadProbe(
    int index, const char *filename)
{
    return LoadAnimationDocumentSlot(index, filename);
}

extern "C" AnimationDocumentView *__stdcall AnimationDocumentCreateProbe(
    AnimationDocumentSlotsView *manager, int index, const char *filename)
{
    return CreateAnimationDocument(manager, index, filename);
}

extern "C" void __stdcall AnimationDocumentDestroyProbe(AnimationDocumentView *document)
{
    DestroyAnimationDocumentContents(document);
}
