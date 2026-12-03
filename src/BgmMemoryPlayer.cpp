#include "BgmMemoryPlayer.hpp"
#include "BgmPause.hpp"
#include <string.h>

namespace
{
struct MemoryBgmArchive : PausableBgmStreamView
{
    MemoryBgmArchive()
    {
        stream.format = 0;
        *reinterpret_cast<DWORD *>(stream.unknown000) = 0;
        stream.clipBytes = 0;
        stream.memoryBacked = 0;
    }
};
}

HRESULT BgmSoundDevice::CreateMemoryBgmPlayer(CStreamingSound **out, const unsigned char *pcm,
    DWORD pcmBytes, const BgmStreamFormatView *format, GUID algorithm,
    unsigned int notifyCount, DWORD segmentSize, HANDLE event)
{
    if (!directSound)
        return CO_E_NOTINITIALIZED;

    BgmSoundBufferView *buffer = 0;
    BgmDirectSoundNotifyView *notify = 0;
    MemoryBgmArchive *archive = new MemoryBgmArchive;
    archive->stream.format = format;
    archive->stream.data = pcm;
    archive->stream.readHead = pcm;
    archive->stream.dataSize = pcmBytes;
    archive->stream.memoryBacked = 1;

    BgmBufferDescriptor descriptor;
    memset(&descriptor, 0, sizeof(descriptor));
    const DWORD bufferBytes = segmentSize * notifyCount;
    descriptor.size = sizeof(descriptor);
    descriptor.flags = 0x18188;
    descriptor.bytes = bufferBytes;
    descriptor.algorithm = algorithm;
    descriptor.format = reinterpret_cast<tWAVEFORMATEX *>(
        reinterpret_cast<unsigned char *>(const_cast<BgmStreamFormatView *>(archive->stream.format)) + 0x20);
    // Retail leaves the archive and any returned interface live on these early failures.
    if (FAILED(directSound->CreateSoundBuffer(&descriptor, &buffer, 0)))
        return E_FAIL;
    if (FAILED(reinterpret_cast<IUnknown *>(buffer)->QueryInterface(
        g_BgmNotifyInterface, reinterpret_cast<void **>(&notify))))
        return E_FAIL;

    BgmBufferNotification *positions = new BgmBufferNotification[notifyCount];
    if (!positions)
        return E_OUTOFMEMORY;
    unsigned int i = 0;
    DWORD offset = segmentSize - 1;
    for (; i < notifyCount; ++i)
    {
        positions[i].offset = offset;
        positions[i].event = event;
        offset += segmentSize;
    }
    if (FAILED(notify->SetNotificationPositions(notifyCount, positions)))
    {
        if (notify)
        {
            notify->Release();
            notify = 0;
        }
        delete[] positions;
        return E_FAIL;
    }
    if (notify)
    {
        notify->Release();
        notify = 0;
    }
    delete[] positions;

    *out = new CStreamingSound(buffer, bufferBytes, &archive->stream, segmentSize);
    (*out)->descriptor = descriptor;
    (*out)->device = &directSound;
    (*out)->notificationEvent = event;
    (*out)->pumping = 0;
    return S_OK;
}
