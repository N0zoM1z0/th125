#pragma once
#include <windows.h>
#include <stddef.h>

struct PbgLowLevelFileView
{
    const unsigned int *vtable;
    HANDLE handle;
    unsigned int access;

    ~PbgLowLevelFileView();
    PbgLowLevelFileView *DestroyAndMaybeDelete(unsigned int flags);
    unsigned char Open(const char *filename, const char *mode);
    void Close();
    unsigned int Read(void *destination, unsigned int length);
    unsigned char Write(const void *source, unsigned int length);
    unsigned int Tell();
    unsigned int Size();
    unsigned char Seek(int offset, unsigned int origin);
    void *ReadWhole(unsigned int maximumSize);
};
typedef char PbgLowLevelFileSize[(sizeof(PbgLowLevelFileView) == 0xc) ? 1 : -1];
typedef char PbgLowLevelFileHandleOffset[(offsetof(PbgLowLevelFileView, handle) == 4) ? 1 : -1];

void __fastcall ResolvePbgDiskPath(char *destination, const char *filename);
