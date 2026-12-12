#include "RuntimeScreenshot.hpp"

// The CRT worker function pointer is retained by the actual capture body.
extern "C" int __stdcall RuntimeScreenshotProbe(const char *filename)
{
    return CaptureRuntimeScreenshot(filename);
}
