#include "SoundManagerRelease.hpp"
#include "BgmStop.hpp"

extern "C" HRESULT __stdcall BgmStopProbe(BgmWorkerView *, BgmFadePlayerView *, int);

// Keep independent worker and playback callers in the diagnostic link.
extern "C" int __stdcall SoundManagerReleaseProbe(int operation, BgmWorkerView *worker,
    BgmFadePlayerView *player, int closeStream)
{
    if (operation == 3)
        return ReleaseSoundManager();
    return BgmStopProbe(worker, player, closeStream);
}
