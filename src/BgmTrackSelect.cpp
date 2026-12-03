#include "BgmTrackSelect.hpp"
#include "BgmTrackLookup.hpp"
#include "BgmClip.hpp"
#include "BulletSoundQueue.hpp"

int __stdcall SelectBgmTrackByName(const char *path)
{
    if (!g_BgmFadePlayer)
        return -1;

    const BgmTrackDirectoryView &directory =
        reinterpret_cast<const BgmTrackDirectoryView &>(g_BulletSoundPlayer);
    const int index = FindBgmTrackIndex(&directory, path);
    PausableBgmStreamView *stream =
        reinterpret_cast<PausableBgmStreamView *>(g_BgmFadePlayer->stream);
    const BgmStreamFormatView *format =
        reinterpret_cast<const BgmStreamFormatView *>(&directory.tracks[index]);
    LoadBgmClipAt(stream, format, 0);
    TraceAudioCommand("Streming BGM Reopen %d\r\n", index);
    return 0;
}
