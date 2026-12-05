#include "PbgLowLevelFile.hpp"
#include <stdlib.h>

void PbgLowLevelFileView::Close()
{
    if (handle != INVALID_HANDLE_VALUE)
    {
        CloseHandle(handle);
        handle = INVALID_HANDLE_VALUE;
        access = 0;
    }
}

unsigned int PbgLowLevelFileView::Read(void *destination, unsigned int length)
{
    DWORD count = 0;
    if (access != GENERIC_READ)
        return 0;
    ReadFile(handle, destination, length, &count, 0);
    return count;
}

unsigned char PbgLowLevelFileView::Write(const void *source, unsigned int length)
{
    DWORD written = 0;
    if (access != GENERIC_WRITE)
        return false;
    WriteFile(handle, source, length, &written, 0);
    return length == written;
}

unsigned int PbgLowLevelFileView::Tell()
{
    if (handle == INVALID_HANDLE_VALUE) return 0;
    return SetFilePointer(handle, 0, 0, FILE_CURRENT);
}

unsigned int PbgLowLevelFileView::Size()
{
    if (handle == INVALID_HANDLE_VALUE)
        return 0;
    return GetFileSize(handle, 0);
}

unsigned char PbgLowLevelFileView::Seek(int offset, unsigned int origin)
{
    if (handle == INVALID_HANDLE_VALUE) return 0;
    SetFilePointer(handle, offset, 0, origin);
    return 1;
}

void *PbgLowLevelFileView::ReadWhole(unsigned int maximumSize)
{
    if (access != GENERIC_READ)
        return 0;

    typedef unsigned int (__thiscall *GetSize)(PbgLowLevelFileView *);
    typedef unsigned int (__thiscall *Tell)(PbgLowLevelFileView *);
    typedef unsigned char (__thiscall *SeekTo)(PbgLowLevelFileView *, int, unsigned int);
    typedef unsigned int (__thiscall *ReadBytes)(PbgLowLevelFileView *, void *, unsigned int);
    unsigned int length = reinterpret_cast<GetSize>(vtable[5])(this);
    if (length > maximumSize)
        return 0;
    void *buffer = malloc(length);
    if (!buffer)
        return 0;
    unsigned int pos = reinterpret_cast<Tell>(vtable[4])(this);
    if (!reinterpret_cast<SeekTo>(vtable[6])(this, pos, 0))
        return 0;
    if (!reinterpret_cast<ReadBytes>(vtable[2])(this, buffer, length))
    {
        free(buffer);
        return 0;
    }
    reinterpret_cast<SeekTo>(vtable[6])(this, pos, 0);
    return buffer;
}
