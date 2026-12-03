#include "AnimationDocumentQueue.hpp"
#include "AnimationDocumentLifetime.hpp"

extern "C" int __stdcall AnimationTextureProbe(AnimationDocumentView *file,
    AnimationDocumentView *other, int index, AnimationChunkHeaderView *chunk,
    const AnimationSpriteView *sprite);

extern "C" int __stdcall AnimationDocumentQueueProbe(AnimationDocumentView *file,
    AnimationDocumentView *other, int index, AnimationChunkHeaderView *chunk,
    const AnimationSpriteView *sprite, const char *immediate,
    AnimationDocumentSlotsView *manager, unsigned int discardIndex)
{
    if (manager) DiscardAnimationDocumentSlot(manager, discardIndex);
    if (file) AnimationTextureProbe(file, other, index, chunk, sprite);
    if (immediate) LoadAnimationDocumentNow(immediate);
    return ProcessAnimationDocumentQueue();
}
