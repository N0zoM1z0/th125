#include "BgmFilePlayer.hpp"
#include "BgmClip.hpp"
#include <string.h>

namespace
{
struct FileBgmArchive : PausableBgmStreamView
{
    FileBgmArchive()
    {
        stream.format = 0;
        *reinterpret_cast<DWORD *>(stream.unknown000) = 0;
        stream.clipBytes = 0;
        stream.memoryBacked = 0;
    }
    ~FileBgmArchive()
    {
        if (stream.storageMode == 1)
        {
            CloseHandle(stream.file);
            stream.file = INVALID_HANDLE_VALUE;
        }
    }
};
}

HRESULT __stdcall CreateFileBgmPlayer(BgmSoundDevice *device, CStreamingSound **out,
    const char *filename, GUID algorithm, DWORD segmentSize, HANDLE event, unsigned int notifyCount,
    const BgmStreamFormatView *format)
{
    if (!device->directSound)
        return CO_E_NOTINITIALIZED;
    BgmSoundBufferView *buffer = 0;
    BgmDirectSoundNotifyView *notify = 0;
    FileBgmArchive *archive = new FileBgmArchive;
    archive->stream.memoryBacked = 0;
    archive->stream.storageMode = 1;
    if (OpenBgmStreamFile(archive, filename, format) != S_OK)
    {
        delete archive;
        return E_FAIL;
    }

    BgmBufferDescriptor descriptor;
    memset(&descriptor, 0, sizeof(descriptor));
    const DWORD bufferBytes = segmentSize * notifyCount;
    descriptor.size = sizeof(descriptor);
    descriptor.flags = 0x18188;
    descriptor.bytes = bufferBytes;
    descriptor.algorithm = algorithm;
    descriptor.format = reinterpret_cast<tWAVEFORMATEX *>(
        reinterpret_cast<unsigned char *>(const_cast<BgmStreamFormatView *>(archive->stream.format)) + 0x20);
    // Preserve the original early failure paths, including the owned allocations
    // left live by the retail function on failures after opening the file.
    if (FAILED(device->directSound->CreateSoundBuffer(&descriptor, &buffer, 0)))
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
    (*out)->device = &device->directSound;
    (*out)->notificationEvent = event;
    (*out)->pumping = 0;
    return S_OK;
}
