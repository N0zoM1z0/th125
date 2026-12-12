#include "MainWindow.hpp"
#include "BestShotData.hpp"
#include "ReplaySettingsSnapshot.hpp"
#include "RuntimeFramePacing.hpp"
#include "SceneClock.hpp"
#include <d3d9.h>
#include <direct.h>
#include <string.h>

extern RuntimeFramePacingView g_RuntimePacing;
extern UINT g_RuntimeScreenSaverActive, g_RuntimeLowPowerActive, g_RuntimePowerOffActive;
extern unsigned int g_RuntimeWindowFlags;
extern int g_KeyboardPollingEnabled;
void __cdecl TraceRuntime(const char *format, ...);

namespace
{
// Path buffers in the pacing state, beginning at the HWND.
struct RuntimeEntryPathsView
{
    unsigned char unknown000[0x29];
    char saveDirectory[4096], executableDirectory[4096];
};
typedef char RuntimeEntryPathsOffsets[(offsetof(RuntimeEntryPathsView, saveDirectory) == 0x29 &&
    offsetof(RuntimeEntryPathsView, executableDirectory) == 0x1029) ? 1 : -1];

typedef HRESULT (WINAPI *DwmEnableCompositionFn)(UINT);
}

void InitializeRuntimePaths(RuntimeFramePacingView *pacing)
{
    SystemParametersInfoA(SPI_GETSCREENSAVEACTIVE, 0, &g_RuntimeScreenSaverActive, 0);
    SystemParametersInfoA(SPI_GETLOWPOWERACTIVE, 0, &g_RuntimeLowPowerActive, 0);
    SystemParametersInfoA(SPI_GETPOWEROFFACTIVE, 0, &g_RuntimePowerOffActive, 0);
    SystemParametersInfoA(SPI_SETSCREENSAVEACTIVE, FALSE, 0, SPIF_SENDCHANGE);
    SystemParametersInfoA(SPI_SETLOWPOWERACTIVE, FALSE, 0, SPIF_SENDCHANGE);
    SystemParametersInfoA(SPI_SETPOWEROFFACTIVE, FALSE, 0, SPIF_SENDCHANGE);

    SceneClockRuntimeView &clock = reinterpret_cast<SceneClockRuntimeView &>(g_MainRuntime);
    QueryPerformanceFrequency(&clock.frequency);
    QueryPerformanceCounter(&clock.origin);

    RuntimeEntryPathsView *paths = reinterpret_cast<RuntimeEntryPathsView *>(pacing);
    GetEnvironmentVariableA("APPDATA", paths->saveDirectory, sizeof(paths->saveDirectory));
    if (paths->saveDirectory[0])
    {
        strcat(paths->saveDirectory, "\\ShanghaiAlice");
        _mkdir(g_SaveWorkingDirectory);
        strcat(paths->saveDirectory, "\\th125");
        _mkdir(g_SaveWorkingDirectory);
        strcat(paths->saveDirectory, "\\");
        TraceRuntime("%d\n", paths->saveDirectory);
    }
    if (GetModuleFileNameA(0, paths->executableDirectory, sizeof(paths->executableDirectory)))
    {
        char *last = strrchr(paths->executableDirectory, '\\');
        if (last)
            *last = '\0';
        TraceRuntime("%d\n", paths->executableDirectory);
    }
    _chdir(paths->saveDirectory);
    _mkdir("replay");
    _chdir(paths->executableDirectory);

    HMODULE library = LoadLibraryA("dwmapi.dll");
    if (library)
    {
        DwmEnableCompositionFn enable = reinterpret_cast<DwmEnableCompositionFn>(
            GetProcAddress(library, "DwmEnableComposition"));
        if (enable)
            enable(0);
    }
}

namespace
{
struct RuntimeWindowCreationView
{
    unsigned char unknown000[0x10];
    RECT windowRect;
    unsigned char unknown020[0x58 - 0x20];
    HWND soundWindow;
    unsigned char unknown05c[0xf4 - 0x5c];
    D3DPRESENT_PARAMETERS presentation;
    unsigned char unknown12c[0x1c8 - 0x12c];
    ReplaySettingsSnapshotView settings;
    unsigned char unknown204[0x2b80 - 0x204];
    int sceneGate;
    int sceneGateDefaults[4][3];
};

typedef char RuntimeWindowCreationOffsets[(offsetof(RuntimeWindowCreationView, soundWindow) == 0x58 &&
    offsetof(RuntimeWindowCreationView, presentation) == 0xf4 && offsetof(RuntimeWindowCreationView, settings) == 0x1c8 &&
    offsetof(RuntimeWindowCreationView, sceneGateDefaults) == 0x2b84) ? 1 : -1];

const char kWindowTitle[] = "\x83\x5f\x83\x75\x83\x8b\x83\x58\x83\x7c\x83\x43\x83\x89\x81\x5b"
    "\x81\x40\x81\x60 " "\x93\x8c\x95\xfb\x95\xb6\x89\xd4\x92\x9f ver 1.00a";
}

int CreateRuntimeWindow(HINSTANCE instance)
{
    RuntimeWindowCreationView &runtime = reinterpret_cast<RuntimeWindowCreationView &>(g_MainRuntime);
    WNDCLASSA windowClass = {};
    windowClass.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
    windowClass.hCursor = LoadCursorA(0, IDC_ARROW);
    windowClass.hInstance = instance;
    windowClass.lpfnWndProc = MainWindowProc;
    g_KeyboardPollingEnabled = 1;
    g_RuntimePacing.fullscreenCursorState = 0;
    windowClass.lpszClassName = "BASE";
    RegisterClassA(&windowClass);

    unsigned int flags = (g_RuntimeWindowFlags & ~0xcu) | ((runtime.settings.value1d & 3) << 2);
    runtime.presentation.Windowed = (flags & 0xc) != 0;
    if (runtime.settings.value1e == 0 && runtime.settings.value23 == 2)
        flags |= 0x10;
    else
        flags &= ~0x10u;
    g_RuntimeWindowFlags = flags;
    runtime.sceneGateDefaults[0][0] = runtime.sceneGateDefaults[0][1] = 15;
    runtime.sceneGateDefaults[0][2] = 0;
    runtime.sceneGateDefaults[1][0] = runtime.sceneGateDefaults[1][1] = 12;
    runtime.sceneGateDefaults[1][2] = 0;
    runtime.sceneGateDefaults[2][0] = runtime.sceneGateDefaults[2][1] = 12;
    runtime.sceneGateDefaults[2][2] = 0;
    runtime.sceneGateDefaults[3][0] = runtime.sceneGateDefaults[3][1] = 8;
    runtime.sceneGateDefaults[3][2] = 0;
    runtime.sceneGate = 0;

    HWND window;
    if (!runtime.presentation.Windowed)
    {
        window = CreateWindowExA(0, "BASE", kWindowTitle, WS_VISIBLE | WS_POPUP,
            0, 0, 640, 480, 0, 0, instance, 0);
    }
    else
    {
        int width, height;
        unsigned int scale = (flags >> 2) & 3;
        if (scale == 3)
        {
            width = GetSystemMetrics(SM_CXFIXEDFRAME) * 2 + 1280;
            height = GetSystemMetrics(SM_CYFIXEDFRAME) * 2 + 960;
        }
        else if (scale == 2)
        {
            width = GetSystemMetrics(SM_CXFIXEDFRAME) * 2 + 960;
            height = GetSystemMetrics(SM_CYFIXEDFRAME) * 2 + 720;
        }
        else
        {
            width = GetSystemMetrics(SM_CXFIXEDFRAME) * 2 + 640;
            height = GetSystemMetrics(SM_CYFIXEDFRAME) * 2 + 480;
        }
        height += GetSystemMetrics(SM_CYCAPTION);
        window = CreateWindowExA(0, "BASE", kWindowTitle,
            WS_VISIBLE | WS_SYSMENU | WS_MINIMIZEBOX | WS_MAXIMIZEBOX,
            runtime.settings.value28, runtime.settings.value2c, width, height, 0, 0, instance, 0);
    }
    g_RuntimePacing.window = window;
    GetWindowRect(window, &runtime.windowRect);
    runtime.soundWindow = g_RuntimePacing.window;
    if (!runtime.soundWindow)
        return 1;
    SendMessageA(g_RuntimePacing.window, WM_SYSCOMMAND, SC_MINIMIZE, 0);
    Sleep(16);
    SendMessageA(g_RuntimePacing.window, WM_SYSCOMMAND, SC_RESTORE, 0);
    return 0;
}
