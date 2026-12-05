#include "PbgLowLevelFile.hpp"
#include <new>

// The scalar deleting destructor performs the same close and vtable
// lifetime as the inline destructor and conditionally frees on bit 0.
PbgLowLevelFileView *PbgLowLevelFileView::DestroyAndMaybeDelete(unsigned int flags)
{
    this->~PbgLowLevelFileView();
    if (flags & 1u)
        ::operator delete(this);
    return this;
}
