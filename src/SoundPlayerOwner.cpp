#include "SoundPlayerOwner.hpp"

CSound::~CSound()
{
    for (unsigned int i = 0; i < bufferCount; ++i)
    {
        if (buffers[i])
        {
            reinterpret_cast<IUnknown *>(buffers[i])->Release();
            buffers[i] = 0;
        }
    }
    if (buffers)
    {
        delete[] buffers;
        buffers = 0;
    }
    BgmStreamView *archiveStream = stream;
    if (archiveStream)
    {
        if (archiveStream->storageMode == 1)
        {
            CloseHandle(archiveStream->file);
            archiveStream->file = INVALID_HANDLE_VALUE;
        }
        delete archiveStream;
        stream = 0;
    }
}

CStreamingSound::~CStreamingSound() {}
