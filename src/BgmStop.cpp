#include "BgmStop.hpp"

HRESULT __stdcall StopBgmPlayback(BgmFadePlayerView *player, int closeStream)
{
    if (!player->buffers) return CO_E_NOTINITIALIZED;
    HRESULT result = 0;
    player->playing = 0;
    player->unknown034 = 0;
    for (unsigned int i = 0; i < player->bufferCount; ++i)
    {
        BgmSoundBufferView *buffer = player->buffers[i];
        result |= buffer->vtable->stop(buffer);
        buffer = player->buffers[i];
        result |= buffer->vtable->setCurrentPosition(buffer, 0);
    }
    player->fadeMode = 0;
    if (closeStream)
    {
        BgmStreamView *stream = player->stream;
        if (stream->storageMode == 1)
        {
            CloseHandle(stream->file);
            stream->file = INVALID_HANDLE_VALUE;
        }
    }
    return result;
}

void __stdcall ShutdownBgmWorker(BgmWorkerView *worker)
{
    if (!worker->player) return;
    StopBgmPlayback(worker->player, 1);
    if (worker->thread)
    {
        PostThreadMessageA(worker->threadId, WM_QUIT, 0, 0);
        while (WaitForSingleObject(worker->thread, 0x100) != WAIT_OBJECT_0)
            PostThreadMessageA(worker->threadId, WM_QUIT, 0, 0);
        CloseHandle(worker->thread);
        CloseHandle(worker->workerResource);
        worker->thread = 0;
    }
    if (worker->player)
    {
        worker->player->vtable->release(worker->player, 1);
        worker->player = 0;
    }
}
