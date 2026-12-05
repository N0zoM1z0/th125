#include "AnimationCreation.hpp"

// The animation script interpreter creates child VMs with dynamic arguments.
extern "C" int *__stdcall AnimationChildCreationProbe(AnimationDocumentView *document,
    int *id, int script, CreatedAnimationVmView *parent, unsigned int flags)
{
    *id = CreateChildDocumentAnimation(document, script, parent, flags).value;
    return id;
}
