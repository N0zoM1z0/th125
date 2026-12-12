#include "RuntimeScreenshot.hpp"
#include "SharedFile.hpp"
#include <stdlib.h>
#include <string.h>

// Capture the filename in the writer's own storage before opening the
// shared output file. The native uses a 4096-byte local path buffer.
void __cdecl RuntimeScreenshotWriteThread(void *)
{
    RuntimeScreenshotState &capture = ScreenshotState();
    char filename[4096];
    strcpy(filename, capture.filename);
    OpenSharedFileForWrite(filename);
    if (g_SharedFile != INVALID_HANDLE_VALUE)
    {
        DWORD written;
        WriteFile(g_SharedFile, &capture.fileHeader, sizeof(capture.fileHeader), &written, 0);
        if (written != sizeof(capture.fileHeader))
        {
            CloseHandle(g_SharedFile);
            UnlockSharedFile();
        }
    }
    WriteSharedFile(capture.info, sizeof(BITMAPINFOHEADER));
    WriteSharedFile(capture.pixels, 640 * 480 * 3);
    CloseSharedFile();

    if (capture.info)
    {
        free(capture.info);
        capture.info = 0;
    }
    if (capture.pixels)
    {
        free(capture.pixels);
        capture.pixels = 0;
    }
    capture.thread = 0;
}
