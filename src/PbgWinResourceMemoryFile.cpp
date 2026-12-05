#include "PbgWinResourceMemoryFile.hpp"
#include <new>
#include <stdlib.h>
#include <string.h>

extern const unsigned int g_PbgMemFileVtable[];
extern const unsigned int g_PbgIFileVtable[];

PbgWinResourceMemoryFileView::~PbgWinResourceMemoryFileView()
{
    vtable = g_PbgMemFileVtable;
    if (buffer)
    {
        free(buffer);
        buffer = 0;
    }
    buffer = 0;
    size = 0;
    cursor = 0;
    vtable = g_PbgIFileVtable;
}

PbgWinResourceMemoryFileView *
PbgWinResourceMemoryFileView::DestroyAndMaybeDelete(unsigned int flags)
{
    vtable = g_PbgMemFileVtable;
    if (buffer)
    {
        free(buffer);
        buffer = 0;
    }
    buffer = 0;
    size = 0;
    cursor = 0;
    vtable = g_PbgIFileVtable;
    if (flags & 1u) ::operator delete(this);
    return this;
}
