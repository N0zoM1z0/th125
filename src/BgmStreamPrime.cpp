#include "BgmPlayback.hpp"
#include "BgmStreamRead.hpp"

BgmSoundBufferView *BgmFadePlayerView::FirstBuffer()
{
    if (!buffers || !bufferCount) return 0;
    return *buffers;
}

HRESULT __stdcall PrimeBgmStream(BgmFadePlayerView *player)
{
    if (!*player->buffers || !player->stream) return CO_E_NOTINITIALIZED;
    player->lastPlayCursor = 0;
    player->playedBytes = 0;
    player->lockCursor = 0;
    player->draining = 0;

    BgmSoundBufferView *buffer = *player->buffers;
    HRESULT result;
    if (!buffer)
    {
        result = CO_E_NOTINITIALIZED;
    RestoreFailed:
        return result;
    }
    int restored;
    result = RestoreBgmBuffer(buffer, &restored);
    if (FAILED(result)) goto RestoreFailed;
    if (restored)
    {
        result = player->RefillBuffer(*player->buffers, 0);
        if (FAILED(result)) goto RestoreFailed;
    }

    BgmStreamView *stream = player->stream;
    if (stream->memoryBacked)
    {
        stream->readHead = stream->data;
        LONG size = stream->format->dataSize;
        if (size > 0) stream->dataSize = size;
    }
    else
    {
        HANDLE file = stream->file;
        if (file != INVALID_HANDLE_VALUE && file)
        {
            SetFilePointer(file, stream->format->dataOffset + g_BgmStreamFileBase, 0, FILE_BEGIN);
            stream->bytesRemaining = stream->format->dataSize;
        }
    }
    buffer = *player->buffers;
    return buffer->vtable->setCurrentPosition(buffer, 0);
}
