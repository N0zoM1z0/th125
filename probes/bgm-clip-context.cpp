// Compile-only entry combining the archive-open, clip-select, resume, and pump paths.
#include "BgmClip.hpp"
#include "BgmWorkerThread.hpp"
#include "BgmPlayback.hpp"

extern "C" HRESULT __stdcall BgmClipProbe(BgmWorkerPumpView *worker,
    const char *archive, const BgmStreamFormatView *format, int command)
{
    PausableBgmStreamView *stream = reinterpret_cast<PausableBgmStreamView *>(worker->player.stream);
    if (command == 1)
        return OpenBgmStreamFile(stream, archive, format);
    if (command == 2)
        return LoadBgmClipAt(stream, format, 0);
    if (command == 3)
        return PumpBgmStream(&worker->player);
    if (!worker->pumping)
        return ResumeBgmPlayback(&worker->player);
    return S_FALSE;
}
