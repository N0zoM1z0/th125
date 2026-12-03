#include "BgmStreamRead.hpp"
#include <string.h>

static __forceinline bool ResetBgmReadHead(BgmStreamView *stream)
{
    if (stream->memoryBacked)
    {
        stream->readHead = stream->data;
        LONG size = stream->format->dataSize;
        if (size > 0)
            stream->dataSize = size;
        return true;
    }

    HANDLE file = stream->file;
    if (file == INVALID_HANDLE_VALUE || !file)
        return false;
    SetFilePointer(file, stream->format->dataOffset + g_BgmStreamFileBase, 0, FILE_BEGIN);
    stream->bytesRemaining = stream->format->dataSize;
    return true;
}

HRESULT BgmFadePlayerView::RefillBuffer(BgmSoundBufferView *buffer, int repeat)
{
    BgmFadePlayerView *player = this;
    void *destination = 0;
    DWORD lockedSize = 0;
    DWORD read = 0;
    if (!buffer) return CO_E_NOTINITIALIZED;

    DWORD status;
    HRESULT result = buffer->vtable->getStatus(buffer, &status);
    if (FAILED(result)) return result;
    if (status & 2)
    {
        do
        {
            if (buffer->vtable->restore(buffer) == static_cast<HRESULT>(0x88780096u))
                Sleep(10);
        } while (buffer->vtable->restore(buffer) != S_OK);
    }

    result = buffer->vtable->lock(buffer, 0, player->bufferSize, &destination, &lockedSize, 0, 0, 0);
    if (FAILED(result)) return result;
    ResetBgmReadHead(player->stream);
    result = player->stream->ReadBgmStream(destination, lockedSize, &read);
    if (FAILED(result)) return result;

    DWORD filled = read;
    if (!filled)
        memset(destination, player->stream->format->bitsPerSample == 8 ? 0x80 : 0, lockedSize);
    else if (filled < lockedSize)
    {
        if (repeat)
        {
            do
            {
                if (!ResetBgmReadHead(player->stream)) return CO_E_NOTINITIALIZED;
                result = player->stream->ReadBgmStream(
                    static_cast<unsigned char *>(destination) + filled, lockedSize - filled, &read);
                if (FAILED(result)) return result;
                filled += read;
            } while (filled < lockedSize);
        }
        else
            memset(static_cast<unsigned char *>(destination) + filled,
                player->stream->format->bitsPerSample == 8 ? 0x80 : 0, lockedSize - filled);
    }

    buffer->vtable->unlock(buffer, destination, lockedSize, 0, 0);
    return S_OK;
}
