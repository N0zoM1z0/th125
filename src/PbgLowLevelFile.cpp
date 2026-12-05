#include "PbgLowLevelFile.hpp"
#include <new>

extern const unsigned int g_PbgFileVtable[];
extern const unsigned int g_PbgIFileVtable[];

PbgLowLevelFileView::~PbgLowLevelFileView()
{
    vtable = g_PbgFileVtable;
    if (handle != INVALID_HANDLE_VALUE)
    {
        CloseHandle(handle);
        handle = INVALID_HANDLE_VALUE;
        access = 0;
    }
    vtable = g_PbgIFileVtable;
}

PbgLowLevelFileView *PbgLowLevelFileView::DestroyAndMaybeDelete(unsigned int flags)
{
    vtable = g_PbgFileVtable;
    if (handle != INVALID_HANDLE_VALUE)
    {
        CloseHandle(handle);
        handle = INVALID_HANDLE_VALUE;
        access = 0;
    }
    vtable = g_PbgIFileVtable;
    if (flags & 1u)
        ::operator delete(this);
    return this;
}
