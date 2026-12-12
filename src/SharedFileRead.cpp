#include "SharedFile.hpp"
#include <stdlib.h>

// The open reader owns the shared handle. Preserve the selected handle across
// allocation, and close that handle if allocation fails.
unsigned char *__stdcall ReadSharedReplayBytes(unsigned int size)
{
    if (g_SharedFile == INVALID_HANDLE_VALUE)
        return 0;
    HANDLE file = g_SharedFile;
    unsigned char *buffer = static_cast<unsigned char *>(malloc(size));
    if (!buffer)
    {
        CloseHandle(file);
        return 0;
    }
    DWORD read;
    ReadFile(file, buffer, size, &read, 0);
    return buffer;
}
