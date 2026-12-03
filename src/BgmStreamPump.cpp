#include "BgmPlayback.hpp"
#include "BgmStreamRead.hpp"
#include <string.h>

static __forceinline HRESULT RestoreSegmentBuffer(BgmSoundBufferView *buffer, int *restored)
{
    if (!buffer) return CO_E_NOTINITIALIZED;
    return RestoreBgmBuffer(buffer, restored);
}

HRESULT __stdcall PumpBgmStream(BgmFadePlayerView *player)
{
    if (!player->buffers || !player->stream) return CO_E_NOTINITIALIZED;

    DWORD firstPlayCursor, writeCursor;
    BgmSoundBufferView *buffer = *player->buffers;
    buffer->vtable->getCurrentPosition(buffer, &firstPlayCursor, &writeCursor);
    if (player->lockCursor >= writeCursor - player->segmentSize && player->lockCursor < writeCursor)
        return CO_E_NOTINITIALIZED;

    int restored;
    HRESULT result = RestoreSegmentBuffer(*player->buffers, &restored);
    if (FAILED(result)) return result;
    if (restored)
    {
        result = player->RefillBuffer(*player->buffers, 0);
        return FAILED(result) ? result : S_OK;
    }

    void *data = 0, *wrapped = 0;
    DWORD size, wrappedSize;
    DWORD read;
    buffer = *player->buffers;
    result = buffer->vtable->lock(buffer, player->lockCursor, player->segmentSize,
        &data, &size, &wrapped, &wrappedSize, 0);
    if (FAILED(result)) return result;
    if (wrapped) return E_UNEXPECTED;
    if (!player->draining)
    {
        result = player->stream->ReadBgmStream(data, size, &read);
        if (FAILED(result)) return result;
        if (read < size)
        {
            DWORD filled = read;
            do
            {
                result = SeekBgmStream(player->stream, 0, true);
                if (FAILED(result)) return result;
                result = player->stream->ReadBgmStream(
                    static_cast<unsigned char *>(data) + filled, size - filled, &read);
                if (FAILED(result)) return result;
                filled += read;
            } while (filled < size);
        }
    }
    else
        memset(data, player->stream->format->bitsPerSample == 8 ? 0x80 : 0, size);
    buffer = *player->buffers;
    buffer->vtable->unlock(buffer, data, size, 0, 0);
    buffer = *player->buffers;
    DWORD playCursor;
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
