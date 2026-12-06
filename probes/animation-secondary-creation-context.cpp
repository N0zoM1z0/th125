#include "AnimationCreation.hpp"

// Gameplay code creates secondary-list document VMs with many scripts.
extern "C" int *__stdcall AnimationSecondaryCreationProbe(AnimationDocumentView *document,
    int *id, int script)
{
    *id = CreateSecondaryDocumentAnimation(document, script).value;
    return id;
}
