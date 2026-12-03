#include "SoundPlayerOwner.hpp"

CSound::CSound(BgmSoundBufferView *const *initial, DWORD bytes, BgmStreamView *archive,
    unsigned int count)
{
    buffers = new BgmSoundBufferView *[count];
    for (unsigned int i = 0; i < count; ++i)
        buffers[i] = initial[i];
    bufferSize = bytes;
    bufferCount = count;
    stream = archive;
    reinterpret_cast<BgmFadePlayerView *>(this)->RefillBuffer(buffers[0], 0);
    BgmSoundBufferView *buffer = buffers[0];
    buffer->vtable->setCurrentPosition(buffer, 0);
    playing = 0;
    resumePending = 0;
}

CStreamingSound::CStreamingSound(BgmSoundBufferView *buffer, DWORD bytes, BgmStreamView *archive,
    DWORD notifySize)
    : CSound(&buffer, bytes, archive, 1)
{
    lastPlayCursor = 0;
    playedBytes = 0;
    segmentSize = notifySize;
    lockCursor = 0;
    draining = 0;
}
