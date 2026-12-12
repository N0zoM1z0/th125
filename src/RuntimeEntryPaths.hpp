#pragma once
#include "RuntimeFramePacing.hpp"

// Launch marker and working directories in the pacing state.
struct RuntimeEntryPathsView
{
    unsigned char unknown000[0x28];
    unsigned char alternateLaunchPath;
    char saveDirectory[4096], executableDirectory[4096];
};

typedef char RuntimeEntryPathsOffsets[(offsetof(RuntimeEntryPathsView, alternateLaunchPath) == 0x28 &&
    offsetof(RuntimeEntryPathsView, saveDirectory) == 0x29 &&
    offsetof(RuntimeEntryPathsView, executableDirectory) == 0x1029) ? 1 : -1];

extern RuntimeFramePacingView g_RuntimePacing;
