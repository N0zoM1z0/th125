#include "BgmTrackPrepare.hpp"
#include "BgmFilePlayer.hpp"
#include "BgmStop.hpp"
#include "BgmWorkerThread.hpp"
#include "MainRuntime.hpp"
#include <string.h>

int __stdcall PrepareRuntimeMusicArchive(BgmTrackDeviceView *self, const char *path)
{
    strcpy(self->archivePath, path);
    if (!self->device) return -1;
    if (!self->ready) return -1;
    BgmWorkerView *worker = reinterpret_cast<BgmWorkerView *>(self);
    ShutdownBgmWorker(worker);
    const BgmStreamFormatView *format = reinterpret_cast<const BgmStreamFormatView *>(self->tracks);
    const unsigned char *wave = reinterpret_cast<const unsigned char *>(format);
    const DWORD align = *reinterpret_cast<const WORD *>(wave + 0x2c);
    const DWORD rate = *reinterpret_cast<const DWORD *>(wave + 0x24);
    DWORD segmentSize = (rate * align * 4) / 16;
    worker->workerResource = CreateEventA(0, FALSE, FALSE, 0);
    const BgmTrackSettingsView &settings = reinterpret_cast<const BgmTrackSettingsView &>(g_MainRuntime);
    self->thread = CreateThread(0, 0, RunBgmWorkerThread, settings.threadContext, 0, &self->threadId);
    segmentSize -= segmentSize % align;
    HRESULT result = CreateFileBgmPlayer(self->device,
        reinterpret_cast<CStreamingSound **>(&worker->player), path, GUID_NULL,
        segmentSize, worker->workerResource, 16, format);
    return FAILED(result) ? -1 : 0;
}
