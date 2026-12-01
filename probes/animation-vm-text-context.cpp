#include "AnimationRuntime.hpp"

extern "C" void __stdcall AnimationVmTextProbe(AnimationVmView *vm,
    COLORREF foreground, COLORREF shadow, int font, unsigned int spacing,
    const char *format, const char *text, int number)
{
    vm->FormatRightAlignedText(foreground, shadow, font, spacing, format,
        text, number, 2.5);
}
