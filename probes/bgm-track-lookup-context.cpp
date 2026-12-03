// Compile-only archive directory lookup used by clip selection.
#include "BgmTrackLookup.hpp"

extern "C" int __stdcall BgmTrackLookupProbe(const BgmTrackDirectoryView *directory, const char *path)
{
    return FindBgmTrackIndex(directory, path);
}
