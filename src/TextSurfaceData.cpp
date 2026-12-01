#include "TextSurface.hpp"

TextSurfaceView g_TextSurface = {{0}, static_cast<D3DFORMAT>(-1)};
TextRandomStateView g_TextRandomState;
HFONT g_TextFont0, g_TextFont1, g_TextFont2, g_TextFontDefault;

const TextPixelFormat g_TextPixelFormats[] = {
    {22, 32, 0, 0xff0000, 0xff00, 0xff},
    {21, 32, 0xff000000, 0xff0000, 0xff00, 0xff},
    {24, 16, 0, 0x7c00, 0x3e0, 0x1f},
    {23, 16, 0, 0xf800, 0x7e0, 0x1f},
    {25, 16, 0x8000, 0x7c00, 0x3e0, 0x1f},
    {26, 16, 0xf000, 0xf00, 0xf0, 0xf},
    {-1, 0, 0, 0, 0, 0}
};
const char g_TextFontFaceGothic[] = "\x82\x6c\x82\x72 \x83\x53\x83\x56\x83\x62\x83\x4e";
const char g_TextFontFaceMincho[] = "\x82\x6c\x82\x72 \x96\xbe\x92\xa9";
