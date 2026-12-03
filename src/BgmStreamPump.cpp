#include "BgmPlayback.hpp"
#include "BgmStreamRead.hpp"
#include <string.h>

HRESULT __stdcall PumpBgmStream(BgmFadePlayerView *player)
{
    if (!player->buffers || !player->stream) return CO_E_NOTINITIALIZED;

    DWORD playCursor, writeCursor;
    BgmSoundBufferView *buffer = *player->buffers;
    buffer->vtable->getCurrentPosition(buffer, &playCursor, &writeCursor);
    if (player->lockCursor >= writeCursor - player->segmentSize && player->lockCursor < writeCursor)
        return CO_E_NOTINITIALIZED;

    buffer = *player->buffers;
    if (!buffer) return CO_E_NOTINITIALIZED;
    int restored;
    HRESULT result = RestoreBgmBuffer(buffer, &restored);
    if (FAILED(result)) return result;
    if (restored)
    {
        result = player->RefillBuffer(*player->buffers, 0);
        return FAILED(result) ? result : S_OK;
    }

    void *data, *wrapped;
    DWORD size, wrappedSize;
    DWORD read = 0;
    DWORD filled = 0;
    buffer = *player->buffers;
    result = buffer->vtable->lock(buffer, player->lockCursor, player->segmentSize,
        &data, &size, &wrapped, &wrappedSize, 0);
    if (FAILED(result)) return result;
    if (wrapped) return E_UNEXPECTED;
    if (player->draining)
        memset(data, player->stream->format->bitsPerSample == 8 ? 0x80 : 0, size);
    else
    {
        result = player->stream->ReadBgmStream(data, size, &read);
        if (FAILED(result)) return result;
        filled = read;
        while (filled < size)
        {
            result = SeekBgmStream(player->stream, 0, true);
            if (FAILED(result)) return result;
            result = player->stream->ReadBgmStream(
                static_cast<unsigned char *>(data) + filled, size - filled, &read);
            if (FAILED(result)) return result;
            filled += read;
        }
    }
    buffer = *player->buffers;
    buffer->vtable->unlock(buffer, data, size, 0, 0);
    buffer = *player->buffers;
    result = buffer->vtable->getCurrentPosition(buffer, &playCursor, 0);
    if (FAILED(result)) return result;

    DWORD previous = player->lastPlayCursor;
    DWORD advanced = playCursor < previous ? player->bufferSize - previous + playCursor : playCursor - previous;
    player->playedBytes += advanced;
    player->lastPlayCursor = playCursor;
    if (player->draining && player->playedBytes >= player->stream->clipBytes)
    {
        buffer = *player->buffers;
        buffer->vtable->stop(buffer);
    }
    player->lockCursor = (player->lockCursor + size) % player->bufferSize;
    return S_OK;
}
