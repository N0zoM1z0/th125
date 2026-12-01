#include "AnimationDocumentMarks.hpp"

extern "C" void __stdcall AnimationDocumentMarksProbe(
    AnimationVmRemovalManagerView *manager, AnimationDocumentView *document)
{
    MarkDocumentVms(manager, document);
}
