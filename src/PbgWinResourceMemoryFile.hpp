#pragma once
#include <windows.h>
#include <stddef.h>

struct PbgWinResourceMemoryFileView
{
    const unsigned int *vtable;
    unsigned int size;
    unsigned char *cursor;
    unsigned char *buffer;

    ~PbgWinResourceMemoryFileView();
    PbgWinResourceMemoryFileView *DestroyAndMaybeDelete(unsigned int flags);
    unsigned char OpenResource(const char *name, const char *unusedMode);
};
typedef char PbgWinResourceMemoryFileSize[(sizeof(PbgWinResourceMemoryFileView)==0x10)?1:-1];
