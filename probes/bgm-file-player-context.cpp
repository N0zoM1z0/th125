#include "BgmFilePlayer.hpp"
#include "BgmTrackPrepare.hpp"

int __stdcall PrepareRuntimeMusicArchive(BgmTrackDeviceView *self, const char *path);

extern "C" int __stdcall BgmFilePlayerProbe(BgmTrackDeviceView *self, const char *path)
{
    return PrepareRuntimeMusicArchive(self, path);
}
