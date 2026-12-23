#include "RuntimeFrameTiming.hpp"
#include "DebugText.hpp"
#include "MainRuntime.hpp"

namespace
{
struct FrameRateRuntimeView
{
    unsigned char unknown000[0x558];
    int mode;
};
}
extern const double g_RuntimeFrameRateFormatBias = 0.05;
extern const char g_RuntimeFrameRateFormat[] = "%2.1ffps";

int __stdcall DrawRuntimeFrameRate(const RuntimeFrameTimingView *time)
{
    int mode = reinterpret_cast<const FrameRateRuntimeView &>(g_MainRuntime).mode;
    if (mode != 15 && mode != 4)
    {
        float fps = time->fps;
        if (g_DebugTextManager)
        {
            unsigned int color;
            if (fps < 30.0) color = 0xff5050ff;
            else if (fps < 40.0f) color = 0xffa0a0ff;
            else color = 0xffffffff;
            CameraVector position;
            position.x = 588.0f;
            position.y = 470.0f;
            position.z = 0.0f;
            g_DebugTextManager->color = color;
            DebugTextId id;
            id = g_DebugTextManager->Print(&position, g_RuntimeFrameRateFormat,
                fps + g_RuntimeFrameRateFormatBias);
            g_DebugTextManager->color = 0xffffffff;
        }
    }
    return 1;
}

int __fastcall RuntimeFrameTimingDrawCallback(void *context)
{
    return DrawRuntimeFrameRate(static_cast<const RuntimeFrameTimingView *>(context));
}
