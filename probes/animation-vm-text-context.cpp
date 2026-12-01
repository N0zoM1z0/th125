#include "AnimationRuntime.hpp"

extern "C" void __stdcall AnimationVmTextProbe(AnimationVmView *vm,
    COLORREF foreground, COLORREF shadow, int font, unsigned int spacing,
    const char *format, const char *text, int number)
{
    vm->FormatRightAlignedText(foreground, shadow, font, spacing, format,
        text, number, 2.5);
}

extern "C" void __stdcall AnimationVmPositionedTextProbe(AnimationVmView *vm,
    COLORREF foreground, COLORREF shadow, int x, int font, unsigned int spacing,
    const char *format, const char *text, int number)
{
    vm->FormatText(foreground, shadow, x, font, spacing, format,
        text, number, 2.5);
}

extern "C" void __stdcall AnimationVmCenteredTextProbe(AnimationVmView *vm,
    COLORREF foreground, COLORREF shadow, int font, unsigned int spacing,
    const char *format, const char *text, int number)
{
    vm->FormatCenteredText(foreground, shadow, font, spacing, format,
        text, number, 2.5);
}
