#include "BgmTrackLookup.hpp"
#include <string.h>

int __stdcall FindBgmTrackIndex(const BgmTrackDirectoryView *directory, const char *path)
{
    char basename[128];
    int index = 0;
    // A forward slash takes precedence, even if a backslash occurs later.
    const char *separator = strrchr(path, '/');
    if (!separator)
        separator = strrchr(path, '\\');
    if (!separator)
        strcpy(basename, path);
    else
        strcpy(basename, separator + 1);

    const BgmTrackView *tracks = directory->tracks;
    while (tracks[index].name[0] && strcmp(tracks[index].name, basename) != 0)
        ++index;
    if (!tracks[index].name[0])
        index = 0;
    return index;
}
