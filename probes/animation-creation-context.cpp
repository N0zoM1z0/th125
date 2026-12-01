#include "AnimationCreation.hpp"

extern "C" int *__stdcall AnimationCreationProbe(AnimationDocumentView *document,
    int *id, int script, int layer, unsigned int flags, const CameraVector *position)
{
    *id = CreateDocumentAnimation(document, script, layer, flags, position).value;
    return id;
}
