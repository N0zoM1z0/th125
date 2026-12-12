#include "RuntimeScreenshot.hpp"

void __stdcall PresentRuntimeDevice(MainRuntimeView *self);
void __stdcall HandleRuntimeScreenshotHotkey(MainRuntimeView *self);

extern "C" void __stdcall RuntimePresentProbe(MainRuntimeView *self, int operation)
{
    if (operation) HandleRuntimeScreenshotHotkey(self);
    else PresentRuntimeDevice(self);
}
