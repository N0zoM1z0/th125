#include "RuntimeScreenshot.hpp"
#include "AnimationBackBufferCopy.hpp"
#include "MainMenuInput.hpp"
#include "FileSystem.hpp"
#include <stdio.h>
#include <direct.h>

extern const char g_RuntimeSnapshotDirectory[] = "snapshot";
extern const char g_RuntimeSnapshotName[] = "%ssnapshot\\th%.3d.bmp";

void __stdcall HandleRuntimeScreenshotHotkey(MainRuntimeView *self)
{
    char filename[MAX_PATH];
    FlushAnimationBackBufferCopies();
    if (g_MainMenuInput.pressed & 0x40000)
    {
        _mkdir(g_RuntimeSnapshotDirectory);
        int index;
        for (index = 0; index < 1000; ++index)
        {
            sprintf(filename, g_RuntimeSnapshotName,
                reinterpret_cast<const char *>(self) + 0x29, index);
            if (!FileExists(filename))
                break;
        }
        if (index < 1000)
            CaptureRuntimeScreenshot(filename);
    }
}
