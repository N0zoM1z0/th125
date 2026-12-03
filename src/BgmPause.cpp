#include "BgmPause.hpp"

HRESULT __stdcall PauseBgmPlayback(BgmFadePlayerView *player)
{
    if (!player->buffers)
        return CO_E_NOTINITIALIZED;
    // unknown034 holds the resume-pending state, independent of playing.
    if (!player->playing)
    {
        player->unknown034 = 0;
        return CO_E_NOTINITIALIZED;
    }

    player->playing = 0;
    player->unknown034 = 1;
    BgmSoundBufferView *buffer = *player->buffers;
    HRESULT result = buffer->vtable->stop(buffer);
    PausableBgmStreamView *paused = reinterpret_cast<PausableBgmStreamView *>(player->stream);
    paused->pausePosition = SetFilePointer(paused->stream.file, 0, 0, FILE_CURRENT);
    BgmStreamView *stream = player->stream;
    if (stream->storageMode == 1)
    {
        CloseHandle(stream->file);
        stream->file = INVALID_HANDLE_VALUE;
    }
    return result;
}
