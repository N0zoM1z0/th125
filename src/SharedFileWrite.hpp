#pragma once
#include "SharedFile.hpp"

inline int WriteSharedFileInline(const void *buffer, unsigned int size)
{
    if (g_SharedFile == INVALID_HANDLE_VALUE)
        return -1;
    DWORD written;
    WriteFile(g_SharedFile, buffer, size, &written, 0);
    if (size != written)
    {
        CloseHandle(g_SharedFile);
        UnlockSharedFile();
        return -2;
    }
    return 0;
}
