#include "AnimationRenderTargets.hpp"
#include "AnimationRuntime.hpp"
#include "AnimationVmRemoval.hpp"
#include "BestShotData.hpp"
#include "CallbackTaskRuntime.hpp"
#include "ErrorLog.hpp"
#include "JoystickInput.hpp"
#include "ReplaySettingsSnapshot.hpp"
#include "RuntimeDeviceState.hpp"
#include "RuntimeFramePacing.hpp"
#include <d3d9.h>
#include "RuntimeShutdown.hpp"
#include "RuntimeSoundThreads.hpp"
#include "RuntimeSurfaces.hpp"
#include "RuntimeThread.hpp"
#include "SceneClock.hpp"
#include "SoundEffectLoad.hpp"
#include "SoundManagerRelease.hpp"
#include "WholeFile.hpp"
#include <mmsystem.h>
#include <string.h>

extern "C" BOOL WINAPI WINNLSEnableIME(HWND window, BOOL enable);

int CheckRuntimeLaunch();
void InitializeRuntimePaths(RuntimeFramePacingView *pacing);
int __stdcall LoadRuntimeConfiguration(MainRuntimeView *runtime);
INT_PTR CALLBACK RuntimeConfigurationDialog(HWND window, UINT message, WPARAM wParam, LPARAM lParam);
int ComputeRuntimeExecutableChecksum();
int CreateRuntimeWindow(HINSTANCE instance);
void ClearRuntimeKeyboardState();
void InitializeRuntimeInput();
int __stdcall StartRuntimeSoundLoading(HWND window);
int CreateRuntimeGraphicsDevice();
int RegisterRuntimeTasks();
int __stdcall DispatchRuntimeFrameUnpaced(RuntimeFramePacingView *pacing);
int __stdcall DispatchRuntimeFrameFixed(RuntimeFramePacingView *pacing);
void __cdecl TraceRuntime(const char *format, ...);
void __stdcall WriteRuntimeLog(const char *path);

extern RuntimeFramePacingView g_RuntimePacing;
extern UINT g_RuntimeScreenSaverActive, g_RuntimeLowPowerActive, g_RuntimePowerOffActive;
extern unsigned int g_RuntimeWindowFlags;
extern int g_RuntimeResizeDelay;
extern int *g_RuntimeStartupStorage;
extern HANDLE g_RuntimeInstanceMutex;
extern RuntimeThreadView g_RuntimeSoundThreadControl;

namespace
{
struct RuntimeEntryGraphicsView
{
    unsigned char unknown000[0x10];
    RECT windowRect;
    unsigned char unknown020[0xf4 - 0x20];
    D3DPRESENT_PARAMETERS presentation, windowedPresentation;
    unsigned char unknown164[0x38];
    D3DDISPLAYMODE adapterMode;
    IUnknown *primarySurface, *secondarySurface, *tertiarySurface;
};

struct RuntimeEntryConfigurationView
{
    unsigned char unknown000[0x1c8];
    ReplaySettingsSnapshotView settings;
};

typedef char RuntimeEntryGraphicsOffsets[(offsetof(RuntimeEntryGraphicsView, presentation) == 0xf4 &&
    offsetof(RuntimeEntryGraphicsView, windowedPresentation) == 0x12c &&
    offsetof(RuntimeEntryGraphicsView, adapterMode) == 0x19c &&
    offsetof(RuntimeEntryGraphicsView, primarySurface) == 0x1ac) ? 1 : -1];
typedef char RuntimeEntryConfigOffset[(offsetof(RuntimeEntryConfigurationView, settings) == 0x1c8) ? 1 : -1];

inline RuntimeEntryGraphicsView &EntryGraphics()
{
    return reinterpret_cast<RuntimeEntryGraphicsView &>(g_MainRuntime);
}

inline ReplaySettingsSnapshotView &EntryConfiguration()
{
    return reinterpret_cast<RuntimeEntryConfigurationView &>(g_MainRuntime).settings;
}

__forceinline void ReleaseRuntimeInterface(void *&object)
{
    if (object)
    {
        static_cast<IUnknown *>(object)->Release();
        object = 0;
    }
}

__forceinline void ReleaseRuntimeSurface(IUnknown *&object)
{
    if (object)
    {
        object->Release();
        object = 0;
    }
}

__forceinline void DispatchRuntimeMessage(MSG &message)
{
    TranslateMessage(&message);
    DispatchMessageA(&message);
}

const char kStartupLog[] = "\x93\x8c\x95\xfb\x93\xae\x8d\xec\x8b\x4c\x98\x5e"
    " --------------------------------------------- \r\n";
const char kAlreadyRunning[] = "\x93\xf1\x82\xc2\x82\xcd\x8b\x4e\x93\xae\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1\r\n";
const char kNoDirect3D[] = "Direct3D \x83\x49\x83\x75\x83\x57\x83\x46\x83\x4e\x83\x67"
    "\x82\xcd\x89\xbd\x8c\xcc\x82\xa9\x8d\xec\x90\xac\x8f\x6f\x97\x88\x82\xc8\x82\xa9\x82\xc1\x82\xbd\r\n";
const char kRestartLog[] = "\x8d\xc4\x8b\x4e\x93\xae\x82\xf0\x97\x76\x82\xb7\x82\xe9\x83\x49\x83\x76\x83\x56\x83\x87\x83\x93"
    "\x82\xaa\x95\xcf\x8d\x58\x82\xb3\x82\xea\x82\xbd\x82\xcc\x82\xc5\x8d\xc4\x8b\x4e\x93\xae\x82\xb5\x82\xdc\x82\xb7\r\n";

enum RuntimeWindowFlags
{
    RuntimeStarted = 1,
    RuntimeResizePending = 2,
    RuntimeWindowScaleMask = 0xc,
    RuntimeFixedStep = 0x10,
    RuntimeDialogExitMask = 0x60
};
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int)
{
    int result = 0;
    MSG message;
    BYTE keyboard[256];
    char path[4096];

    g_RuntimePacing.instance = instance;
    timeBeginPeriod(1);
    int *startupStorage = new int(0);
    g_MainRuntime.flags |= 0x8000;
    g_RuntimeStartupStorage = startupStorage;
    CRITICAL_SECTION *section = g_MainRuntime.criticalSections;
    for (int remaining = 12; remaining != 0; ++section, --remaining)
        InitializeCriticalSection(section);
    AppendLog(&g_RuntimeLog.buffer, kStartupLog);
    g_RuntimeInstanceMutex = CreateMutexA(0, TRUE, "Touhou 12 App");
    if (GetLastError() == ERROR_ALREADY_EXISTS)
    {
        AppendErrorLog(&g_RuntimeLog, kAlreadyRunning);
        goto releasePlatform;
    }
    if (CheckRuntimeLaunch() == -1)
        goto releasePlatform;

    g_MainRuntime.instance = instance;
    InitializeRuntimePaths(&g_RuntimePacing);
    if (LoadRuntimeConfiguration(&g_MainRuntime) != 0)
        goto releasePlatform;

    GetKeyboardState(keyboard);
    if ((EntryConfiguration().flags38 & 0x100) || (keyboard[VK_SHIFT] & 0x80))
        DialogBoxParamA(instance, MAKEINTRESOURCEA(203), 0, RuntimeConfigurationDialog, 0);
    if (g_RuntimeWindowFlags & RuntimeDialogExitMask)
        goto releasePlatform;
    g_RuntimeWindowFlags = (g_RuntimeWindowFlags & ~RuntimeWindowScaleMask) | ((EntryConfiguration().value1d & 3) << 2);
    ComputeRuntimeExecutableChecksum();

restart:
    g_CallbackTaskManager = reinterpret_cast<CallbackTaskManagerView *>(new CallbackTaskRuntimeView);
    g_MainRuntime.d3dInterface = Direct3DCreate9(D3D_SDK_VERSION);
    if (!g_MainRuntime.d3dInterface)
    {
        AppendErrorLog(&g_RuntimeLog, kNoDirect3D);
        goto releasePlatform;
    }
    if (CreateRuntimeWindow(instance) != 0)
        goto releasePlatform;

    InitializeWinmmJoystickCapabilities();
    ClearRuntimeKeyboardState();
    InitializeRuntimeInput();
    g_RuntimeSoundThreadControl.Stop();
    StartRuntimeSoundLoading(g_RuntimePacing.window);
    if (CreateRuntimeGraphicsDevice() != 0)
        goto releasePlatform;

    g_AnimationManager = reinterpret_cast<AnimationManagerView *>(new AnimationVmRemovalManagerView);
    if (!EntryGraphics().presentation.Windowed)
    {
        WINNLSEnableIME(0, FALSE);
        while (ShowCursor(FALSE) >= 0) {}
        SetCursor(0);
    }
    g_SceneClockMinimum = 0.0;
    {
        double now = ReadSceneClock();
        g_RuntimePacing.previousFrameStart = g_RuntimePacing.frameStart = g_RuntimePacing.frameDeadline = now;
        now = ReadSceneClock();
        g_RuntimePacing.lastPresent = g_RuntimePacing.beforePresent = now;
    }
    SetForegroundWindow(g_RuntimePacing.window);

    result = RegisterRuntimeTasks();
    if (result == 0)
    {
        g_RuntimeWindowFlags |= RuntimeStarted;
        result = 0;
        g_RuntimePacing.drawCounter = -4;
        while (!g_RuntimePacing.quitRequested)
        {
            if (PeekMessageA(&message, 0, 0, 0, PM_REMOVE))
            {
                DispatchRuntimeMessage(message);
                continue;
            }

            IDirect3DDevice9 *device = static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice);
            HRESULT status = device->TestCooperativeLevel();
            if (status == D3D_OK && !(g_RuntimeWindowFlags & RuntimeResizePending))
            {
                if (g_RuntimeWindowFlags & RuntimeFixedStep)
                    result = DispatchRuntimeFrameFixed(&g_RuntimePacing);
                else if (EntryGraphics().presentation.PresentationInterval == D3DPRESENT_INTERVAL_ONE && EntryConfiguration().value1e == 0)
                    result = DispatchRuntimeFrame(&g_RuntimePacing);
                else
                    result = DispatchRuntimeFrameUnpaced(&g_RuntimePacing);
                if (result != 0)
                    break;
                g_MainRuntime.flags &= ~0x10;
            }
            else if (status == D3D_OK || status == D3DERR_DEVICENOTRESET)
            {
                g_RuntimeResizeDelay = 10;
                if (g_RuntimeWindowFlags & RuntimeResizePending)
                {
                    if (!(g_RuntimeWindowFlags & RuntimeWindowScaleMask))
                    {
                        GetWindowRect(g_RuntimePacing.window, &EntryGraphics().windowRect);
                        EntryGraphics().windowedPresentation = EntryGraphics().presentation;
                        EntryGraphics().presentation.PresentationInterval = (g_RuntimeWindowFlags & RuntimeFixedStep)
                            ? D3DPRESENT_INTERVAL_IMMEDIATE : D3DPRESENT_INTERVAL_ONE;
                        EntryGraphics().presentation.FullScreen_RefreshRateInHz = 60;
                        EntryGraphics().presentation.Windowed = FALSE;
                        EntryGraphics().presentation.BackBufferFormat = EntryConfiguration().value1a != 0 ? D3DFMT_R5G6B5 : D3DFMT_X8R8G8B8;
                    }
                    else
                    {
                        EntryGraphics().presentation.BackBufferFormat = EntryGraphics().adapterMode.Format;
                        EntryGraphics().presentation.FullScreen_RefreshRateInHz = 0;
                        EntryGraphics().presentation.PresentationInterval = ((g_RuntimeWindowFlags & RuntimeFixedStep) ||
                            EntryGraphics().adapterMode.RefreshRate != 60) ? D3DPRESENT_INTERVAL_IMMEDIATE : D3DPRESENT_INTERVAL_ONE;
                        EntryGraphics().presentation.Windowed = TRUE;
                    }
                }
                ReleaseRuntimeSurfaces();
                ReleaseAnimationRenderTargets();
                status = static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->Reset(&EntryGraphics().presentation);
                if (status != D3D_OK)
                {
                    if (status == D3DERR_DEVICELOST)
                    {
                        TraceRuntime("Reset error D3DERR_DEVICELOST\n", status);
                        continue;
                    }
                    const char *error = 0;
                    if (status == D3DERR_DRIVERINTERNALERROR)
                        error = "Reset error D3DERR_DRIVERINTERNALERROR\n";
                    else if (status == D3DERR_INVALIDCALL)
                        error = "Reset error D3DERR_INVALIDCALL\n";
                    else if (status == D3DERR_OUTOFVIDEOMEMORY)
                        error = "Reset error D3DERR_OUTOFVIDEOMEMORY\n";
                    else if (status == E_OUTOFMEMORY)
                        error = "Reset error E_OUTOFMEMORY\n";
                    if (error)
                        TraceRuntime(error, status);
                    break;
                }

                InitializeRuntimeDeviceState();
                RecreateAnimationRenderTargets();
                g_MainRuntime.flags |= 0x10;
                *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x574) = 3;
                if (g_RuntimeWindowFlags & RuntimeResizePending)
                {
                    unsigned int scale = (g_RuntimeWindowFlags >> 2) & 3;
                    if (scale != 0)
                    {
                        int width, height;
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
                        SetWindowLongA(g_RuntimePacing.window, GWL_STYLE, WS_VISIBLE | WS_CAPTION |
                            WS_SYSMENU | WS_MINIMIZEBOX | WS_MAXIMIZEBOX);
                        SetWindowPos(g_RuntimePacing.window, HWND_TOP, EntryGraphics().windowRect.left, EntryGraphics().windowRect.top,
                            width, height, SWP_FRAMECHANGED | SWP_SHOWWINDOW);
                        ShowWindow(g_RuntimePacing.window, SW_SHOWNORMAL);
                        WINNLSEnableIME(0, TRUE);
                        while (ShowCursor(TRUE) < 0) {}
                    }
                    else
                    {
                        SetWindowLongA(g_RuntimePacing.window, GWL_STYLE, WS_VISIBLE | WS_POPUP);
                        SetWindowPos(g_RuntimePacing.window, HWND_TOP, 0, 0, 640, 480, SWP_FRAMECHANGED);
                        WINNLSEnableIME(0, FALSE);
                        while (ShowCursor(FALSE) >= 0) {}
                        SetCursor(0);
                        g_RuntimePacing.fullscreenCursorState = 0;
                    }
                }
                EnsureRuntimeSurfaces(&g_MainRuntime);
                g_RuntimeWindowFlags &= ~RuntimeResizePending;
            }
        }
    }
    else if (result != -1)
    {
        result = 2;
    }

    EntryConfiguration().value1d = (g_RuntimeWindowFlags >> 2) & 3;
    if (EntryConfiguration().value1d)
    {
        GetWindowRect(g_RuntimePacing.window, &EntryGraphics().windowRect);
        EntryConfiguration().value28 = EntryGraphics().windowRect.left;
        EntryConfiguration().value2c = EntryGraphics().windowRect.top;
    }
    ShutdownRuntime(&g_MainRuntime);
    delete reinterpret_cast<CallbackTaskRuntimeView *>(g_CallbackTaskManager);
    g_CallbackTaskManager = 0;

releasePlatform:
    g_SoundEffectLoadState = 2;
    StopRuntimeSoundThreads();
    ReleaseSoundManager();
    delete reinterpret_cast<AnimationVmRemovalManagerView *>(g_AnimationManager);
    g_AnimationManager = 0;
    ReleaseRuntimeSurface(EntryGraphics().primarySurface);
    ReleaseRuntimeSurface(EntryGraphics().secondarySurface);
    ReleaseRuntimeSurface(EntryGraphics().tertiarySurface);
    ReleaseRuntimeInterface(g_MainRuntime.d3dDevice);
    ReleaseRuntimeInterface(g_MainRuntime.d3dInterface);
    if (g_RuntimePacing.window)
    {
        ShowWindow(g_RuntimePacing.window, SW_HIDE);
        MoveWindow(g_RuntimePacing.window, 0, 0, 0, 0, FALSE);
        DestroyWindow(g_RuntimePacing.window);
        g_RuntimePacing.window = 0;
    }
    while (ShowCursor(TRUE) < 0) {}
    if (result == 2)
    {
        g_RuntimeLog.buffer.end = g_RuntimeLog.buffer.text;
        g_RuntimeLog.buffer.text[0] = '\0';
        AppendLog(&g_RuntimeLog.buffer, kRestartLog);
        if (!EntryGraphics().presentation.Windowed)
            WINNLSEnableIME(0, TRUE);
        for (int i = 0; i < 60; ++i)
        {
            if (PeekMessageA(&message, 0, 0, 0, PM_REMOVE))
                DispatchRuntimeMessage(message);
        }
        g_MainRuntime.flags &= ~0x180;
        goto restart;
    }

    strcpy(path, g_SaveWorkingDirectory);
    strcat(path, "th125.cfg");
    WriteWholeFile(path, &EntryConfiguration(), sizeof(ReplaySettingsSnapshotView));
    timeEndPeriod(1);
    strcpy(path, g_SaveWorkingDirectory);
    strcat(path, "log.txt");
    WriteRuntimeLog(path);
    g_MainRuntime.flags &= ~0x8000;
    section = g_MainRuntime.criticalSections;
    for (int remaining = 12; remaining != 0; ++section, --remaining)
        DeleteCriticalSection(section);
    SystemParametersInfoA(SPI_SETSCREENSAVEACTIVE, g_RuntimeScreenSaverActive, 0, SPIF_SENDCHANGE);
    SystemParametersInfoA(SPI_SETLOWPOWERACTIVE, g_RuntimeLowPowerActive, 0, SPIF_SENDCHANGE);
    SystemParametersInfoA(SPI_SETPOWEROFFACTIVE, g_RuntimePowerOffActive, 0, SPIF_SENDCHANGE);
    WINNLSEnableIME(0, TRUE);
    if (g_RuntimeStartupStorage)
        delete g_RuntimeStartupStorage;
    return 0;
}

void __stdcall WriteRuntimeLog(const char *path)
{
    if (g_RuntimeLog.buffer.end == g_RuntimeLog.buffer.text)
        return;
    AppendLog(&g_RuntimeLog.buffer, "---------------------------------------------------------- \r\n");
    if (g_RuntimeLog.hasError)
        MessageBoxA(0, g_RuntimeLog.buffer.text, "log", MB_ICONERROR);
    WriteWholeFile(path, g_RuntimeLog.buffer.text, strlen(g_RuntimeLog.buffer.text));
}
