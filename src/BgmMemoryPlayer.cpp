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

HRESULT __stdcall CreateMemoryBgmPlayer(CStreamingSound **out, const unsigned char *pcm,
    BgmDirectSoundView **device, DWORD pcmBytes, const BgmStreamFormatView *format,
    GUID algorithm, DWORD segmentSize, HANDLE event)
{
    if (!*device)
        return CO_E_NOTINITIALIZED;

    BgmDirectSoundNotifyView *notify = 0;
    BgmSoundBufferView *buffer = 0;
    MemoryBgmArchive *archive = new MemoryBgmArchive;
    archive->stream.format = format;
    archive->stream.data = pcm;
    archive->stream.readHead = pcm;
    archive->stream.dataSize = pcmBytes;
    archive->stream.memoryBacked = 1;

    BgmBufferDescriptor descriptor;
    memset(&descriptor, 0, sizeof(descriptor));
    descriptor.size = sizeof(descriptor);
    descriptor.flags = 0x18188;
    const DWORD bufferBytes = segmentSize * 16;
    descriptor.bytes = bufferBytes;
    descriptor.algorithm = algorithm;
    descriptor.format = reinterpret_cast<tWAVEFORMATEX *>(
        reinterpret_cast<unsigned char *>(const_cast<BgmStreamFormatView *>(archive->stream.format)) + 0x20);
    // Retail leaves the archive and any returned interface live on these early failures.
    if (FAILED((*device)->CreateSoundBuffer(&descriptor, &buffer, 0)))
        return E_FAIL;
    if (FAILED(reinterpret_cast<IUnknown *>(buffer)->QueryInterface(
        g_BgmNotifyInterface, reinterpret_cast<void **>(&notify))))
        return E_FAIL;

    BgmBufferNotification *positions = new BgmBufferNotification[16];
    if (!positions)
        return E_OUTOFMEMORY;
    DWORD offset = segmentSize - 1;
    for (unsigned int i = 0; i < 16; ++i)
    {
        positions[i].offset = offset;
        positions[i].event = event;
        offset += segmentSize;
    }
    if (FAILED(notify->SetNotificationPositions(16, positions)))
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
    (*out)->device = device;
    (*out)->notificationEvent = event;
    (*out)->pumping = 0;
    return S_OK;
}
