#include "TextFontSettings.hpp"

bool __stdcall DrawOutlinedSurfaceText(TextSurfaceView *state, const char *text,
    int x, int y, HFONT font, COLORREF foreground, COLORREF outline)
{
    if (!text)
        return false;
    SIZE size = {state->width, state->height};
    HDC dc = state->dc;
    HGDIOBJ previous = SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    RECT bounds[7];
    RECT &first = bounds[0], &main = bounds[1], &second = bounds[2],
        &third = bounds[3], &fourth = bounds[4], &fifth = bounds[5], &sixth = bounds[6];
    if (outline != CLR_INVALID)
    {
        SetTextColor(dc, outline);
        first.left = x;
        first.top = y;
        first.right = x + size.cx - 2;
        first.bottom = y + size.cy - 2;
        DrawTextA(dc, text, -1, &first, 0);
        second.left = x + 2;
        second.top = y;
        second.right = x + size.cx + 2;
        second.bottom = y + size.cy;
        third.left = x + 1;
        third.top = y + 2;
        third.right = x + size.cx + 1;
        third.bottom = y + size.cy + 2;
        fourth.left = x + 2;
        fourth.top = y;
        fourth.right = x + size.cx + 2;
        fourth.bottom = y + size.cy;
        fifth.left = x;
        fifth.top = y + 2;
        fifth.right = x + size.cx;
        fifth.bottom = y + size.cy + 2;
        sixth.left = x + 2;
        sixth.top = y + 2;
        sixth.right = x + size.cx + 2;
        sixth.bottom = y + size.cy + 2;
        DrawTextA(dc, text, -1, &second, 0);
        DrawTextA(dc, text, -1, &third, 0);
        DrawTextA(dc, text, -1, &fourth, 0);
        DrawTextA(dc, text, -1, &fifth, 0);
        DrawTextA(dc, text, -1, &sixth, 0);
    }
    SetTextColor(dc, foreground);
    main.left = x + 1;
    main.top = y + 1;
    main.right = size.cx + 1 + x;
    main.bottom = size.cy + 1 + y;
    DrawTextA(dc, text, -1, &main, 0);
    SelectObject(dc, previous);
    return true;
}
