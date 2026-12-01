#include "AnimationRuntime.hpp"
#include "SpriteText.hpp"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

void __cdecl AnimationVmView::FormatText(COLORREF foreground, COLORREF shadow,
    int x, int font, unsigned int spacing, const char *format, ...)
{
    unsigned int height = textHeight;
    char buffer[128];
    va_list arguments;
    va_start(arguments, format);
    vsprintf(buffer, format, arguments);
    va_end(arguments);
    AnimationSpriteView *selected = sprite;
    RenderSpriteText(height, buffer, font, selected->texture->texture,
        selected, x, foreground, shadow, (flags2 >> 4) & 1, spacing);
    flags |= 1;
}

void __cdecl AnimationVmView::FormatRightAlignedText(COLORREF foreground,
    COLORREF shadow, int font, unsigned int spacing, const char *format, ...)
{
    unsigned int height = 17;
    if (textHeight > 0) height = textHeight;
    char buffer[128];
    va_list arguments;
    va_start(arguments, format);
    vsprintf(buffer, format, arguments);
    va_end(arguments);
    unsigned int length = static_cast<unsigned int>(strlen(buffer));
    AnimationSpriteView *selected = sprite;
    int solid = (flags2 >> 4) & 1;
    unsigned int halfAdvance = ((height - 1) * length) >> 1;
    int x = static_cast<int>(selected->width - halfAdvance);
    RenderSpriteText(height, buffer, font, selected->texture->texture, selected,
        x, foreground, shadow, solid, spacing);
    flags |= 1;
}

void __cdecl AnimationVmView::FormatCenteredText(COLORREF foreground,
    COLORREF shadow, int font, unsigned int spacing, const char *format, ...)
{
    unsigned int height = 17;
    if (textHeight > 0) height = textHeight;
    char buffer[128];
    va_list arguments;
    va_start(arguments, format);
    vsprintf(buffer, format, arguments);
    va_end(arguments);
    unsigned int length = static_cast<unsigned int>(strlen(buffer));
    AnimationSpriteView *selected = sprite;
    unsigned int quarterAdvance = ((height - 1) * length) >> 2;
    int x = static_cast<int>(selected->width) / 2 - quarterAdvance;
    RenderSpriteText(height, buffer, font, selected->texture->texture,
        selected, x, foreground, shadow, (flags2 >> 4) & 1, spacing);
    flags |= 1;
}
