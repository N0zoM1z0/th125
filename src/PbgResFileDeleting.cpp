#include "PbgResFileRuntime.hpp"
#include <new>

extern const unsigned int g_PbgIFileVtable[];

PbgResFileRuntimeView *PbgResFileRuntimeView::DestroyAndMaybeDelete(unsigned int flags)
{
    vtable = g_PbgIFileVtable;
    if (flags & 1u) ::operator delete(this);
    return this;
}
