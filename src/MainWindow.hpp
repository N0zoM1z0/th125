#pragma once
#include "MainRuntime.hpp"

// Window-message fields of the runtime rooted at g_MainRuntime.
struct WindowRuntimeView
{
    unsigned char unknown000[0x114];
    BOOL windowed;
    unsigned char unknown118[0xb14 - 0x118];
    WPARAM active;
    BOOL inactive;
    unsigned char unknownb1c[0x2b40 - 0xb1c];
    unsigned int resizeFlags;
};

typedef char WindowedOffset[(offsetof(WindowRuntimeView, windowed) == 0x114) ? 1 : -1];
typedef char WindowActiveOffset[(offsetof(WindowRuntimeView, active) == 0xb14) ? 1 : -1];
typedef char WindowResizeOffset[(offsetof(WindowRuntimeView, resizeFlags) == 0x2b40) ? 1 : -1];

LRESULT CALLBACK MainWindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam);
