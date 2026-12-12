#include "RuntimeFramePacing.hpp"

extern "C" int __stdcall RuntimeFrameDispatchProbe(RuntimeFramePacingView *self, int operation)
{
    if (operation == 0) return DispatchRuntimeFrame(self);
    if (operation == 1) PresentRuntimeFramePaced(self);
    else PresentRuntimeDevice(reinterpret_cast<MainRuntimeView *>(self));
    return 0;
}
