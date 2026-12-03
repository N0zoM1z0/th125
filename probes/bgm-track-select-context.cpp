// Compile-only file selection and alternate loader callers that preserve native LTCG arguments.
#include "BgmClip.hpp"
#include "BgmPlayback.hpp"
#include "BgmTrackLookup.hpp"

#include "BgmTrackSelect.hpp"

extern "C" HRESULT __stdcall BgmTrackSelectProbe(const char *path,
    const BgmTrackDirectoryView *directory, PausableBgmStreamView *stream,
    const BgmStreamFormatView *format, int command)
{
    switch (command)
    {
    case 0: return SelectBgmTrackByName(path);
    case 1: return FindBgmTrackIndex(directory, path);
    case 2: return OpenBgmStreamFile(stream, path, format);
    default: return PumpBgmStream(g_BgmFadePlayer);
    }
}
