#include "AnimationCreation.hpp"

extern "C" int *__stdcall AnimationCreationProbe(AnimationDocumentView *document,
    int *id, int script, int layer, unsigned int flags, const CameraVector *position)
{
    return CreateDocumentAnimation(document, id, script, layer, flags, position);
}
