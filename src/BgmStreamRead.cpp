#include "BgmStreamRead.hpp"
#include <string.h>

HRESULT BgmStreamView::ReadBgmStream(void *destination, DWORD size, DWORD *read)
{
    if (memoryBacked)
    {
        const unsigned char *source = readHead;
        if (!source) return CO_E_NOTINITIALIZED;
        if (read) *read = 0;
        DWORD bytesRead = size;
        const DWORD available = dataSize;
        const unsigned char *start = data;
        if (source + size > start + available)
            bytesRead = static_cast<DWORD>(start - source) + available;
        memcpy(destination, source, bytesRead);
        readHead += bytesRead;
        if (read) *read = bytesRead;
        return S_OK;
    }

    HANDLE inputFile = file;
    if (!inputFile) return CO_E_NOTINITIALIZED;
    if (!destination || !read) return E_INVALIDARG;
    DWORD remaining = bytesRemaining;
    DWORD request = size <= remaining ? size : remaining;
    bytesRemaining = remaining - request;
    // The x86 implementation reuses the incoming destination slot for the count.
    ReadFile(inputFile, destination, request, reinterpret_cast<DWORD *>(&destination), 0);
    *read = reinterpret_cast<DWORD>(destination);
    return S_OK;
}
