#include "BgmStreamRead.hpp"
#include <string.h>

HRESULT __stdcall ReadBgmStream(BgmStreamView *stream, DWORD size, void *destination, DWORD *read)
{
    if (stream->memoryBacked)
    {
        const unsigned char *source = stream->readHead;
        if (!source) return CO_E_NOTINITIALIZED;
        if (read) *read = 0;
        if (source + size > stream->data + stream->dataSize)
            size = static_cast<DWORD>(stream->data - source) + stream->dataSize;
        memcpy(destination, source, size);
        stream->readHead += size;
        if (read) *read = size;
        return S_OK;
    }

    HANDLE file = stream->file;
    if (!file) return CO_E_NOTINITIALIZED;
    if (!destination || !read) return E_INVALIDARG;
    DWORD remaining = stream->bytesRemaining;
    DWORD request = size > remaining ? remaining : size;
    stream->bytesRemaining = remaining - request;
    // The x86 implementation reuses the incoming destination slot for the count.
    ReadFile(file, destination, request, reinterpret_cast<DWORD *>(&destination), 0);
    *read = reinterpret_cast<DWORD>(destination);
    return S_OK;
}
