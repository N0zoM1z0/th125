#pragma once
#include "MainRuntime.hpp"
#include <d3d9.h>

// The capture state is embedded in the runtime at +0x6d0.
struct RuntimeScreenshotState
{
    uintptr_t thread;
    BITMAPFILEHEADER fileHeader;
    unsigned char unknown012[2];
    BITMAPINFO *info;
    unsigned char *pixels;
    char filename[MAX_PATH];
};
typedef char ScreenshotInfoOffset[(offsetof(RuntimeScreenshotState, info) == 0x14) ? 1 : -1];
typedef char ScreenshotFilenameOffset[(offsetof(RuntimeScreenshotState, filename) == 0x1c) ? 1 : -1];
typedef char ScreenshotStateSize[(sizeof(RuntimeScreenshotState) == 0x120) ? 1 : -1];

inline RuntimeScreenshotState &ScreenshotState()
{
    return *reinterpret_cast<RuntimeScreenshotState *>(
        reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x6d0);
}
inline D3DPRESENT_PARAMETERS &ScreenshotPresentation()
{
    return *reinterpret_cast<D3DPRESENT_PARAMETERS *>(
        reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0xf4);
}

int __stdcall CaptureRuntimeScreenshot(const char *filename);
void __cdecl RuntimeScreenshotWriteThread(void *context);
