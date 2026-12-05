#include "PbgMemoryFile.hpp"
#include "PbgResFileRuntime.hpp"
#include <new>
#include <stdlib.h>
#include <string.h>

extern const unsigned int g_PbgMemFileVtable[];
extern const unsigned int g_PbgIFileVtable[];

unsigned char PbgMemoryFileView::Write(const void *, unsigned int)
{
    return 0;
}

PbgMemoryFileView::~PbgMemoryFileView()
{
    vtable = g_PbgMemFileVtable;
    if (buffer)
    {
        free(buffer);
        buffer = 0;
    }
    buffer = 0;
    length = 0;
    cursor = 0;
    vtable = g_PbgIFileVtable;
}

PbgMemoryFileView *PbgMemoryFileView::DestroyAndMaybeDelete(unsigned int flags)
{
    vtable = g_PbgMemFileVtable;
    if (buffer)
    {
        free(buffer);
        buffer = 0;
    }
    buffer = 0;
    length = 0;
    cursor = 0;
    vtable = g_PbgIFileVtable;
    if (flags & 1u) ::operator delete(this);
    return this;
}

void PbgMemoryFileView::Reset()
{
    if (buffer)
    {
        free(buffer);
        buffer = 0;
    }
    buffer = 0;
    length = 0;
    cursor = 0;
}

unsigned char PbgMemoryFileView::Open(const char *filename, const char *mode)
{
    (void)mode;
    buffer = static_cast<unsigned char *>(ReadPbgResourceByName(filename));
    length = GetPbgResourceSizeByName(filename);
    cursor = buffer;
    return buffer != 0;
}

unsigned int PbgMemoryFileView::Read(void *destination, unsigned int requested)
{
    unsigned int available = static_cast<unsigned int>(buffer + length - cursor);
    if (available >= requested)
    {
        memcpy(destination, cursor, requested);
        cursor += requested;
        return requested;
    }
    if (available != 0)
    {
        memcpy(destination, cursor, available);
        cursor += available;
        return available;
    }
    return 0;
}

unsigned int PbgMemoryFileView::Tell() const
{
    return static_cast<unsigned int>(cursor - buffer);
}
unsigned int PbgMemoryFileView::Size() const
{
    return length;
}
