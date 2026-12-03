#include "AnimationDocumentLifetime.hpp"

int ProcessAnimationDocumentQueue();

extern "C" int __stdcall AnimationTextureProbe(AnimationDocumentView *file,
    AnimationDocumentView *other, int index, AnimationChunkHeaderView *chunk,
    const AnimationSpriteView *sprite);

extern "C" int __stdcall AnimationDocumentQueueProbe(AnimationDocumentView *file,
    AnimationDocumentView *other, int index, AnimationChunkHeaderView *chunk,
    const AnimationSpriteView *sprite, const char *immediate)
{
    if (file) AnimationTextureProbe(file, other, index, chunk, sprite);
    if (immediate) LoadAnimationDocumentNow(immediate);
    return ProcessAnimationDocumentQueue();
}
