#include "AnimationBatchRendering.hpp"
#include "ErrorLog.hpp"
#include "ReplaySettingsSnapshot.hpp"
#include "RuntimeCameraFlat.hpp"
#include "RuntimeDeviceState.hpp"
#include "RuntimeEntryPaths.hpp"
#include <string.h>

extern "C" D3DMATRIX *WINAPI D3DXMatrixLookAtLH(D3DMATRIX *out,
    const CameraVector *eye, const CameraVector *at, const CameraVector *up);
extern "C" D3DMATRIX *WINAPI D3DXMatrixPerspectiveFovLH(D3DMATRIX *out,
    float fieldOfView, float aspect, float nearPlane, float farPlane);

extern unsigned int g_RuntimeWindowFlags;

void PrimeDeviceBackBuffers();
void InitializeRuntimeViewport();

namespace
{
struct RuntimeGraphicsStartupView
{
    unsigned char unknown000[0x5c];
    D3DMATRIX view, projection;
    D3DVIEWPORT9 viewport;
    D3DPRESENT_PARAMETERS presentation;
    unsigned char unknown12c[0x19c - 0x12c];
    D3DDISPLAYMODE adapterMode;
    unsigned char unknown1ac[0x1c8 - 0x1ac];
    ReplaySettingsSnapshotView settings;
    unsigned char unknown204[0x57c - 0x204];
    int skipRefreshChange, tryRefreshChange, unknown584;
    unsigned char unknown588[0x59c - 0x588];
    D3DCAPS9 caps;
};

typedef char RuntimeStartupGraphicsOffsets[(offsetof(RuntimeGraphicsStartupView, viewport) == 0xdc &&
    offsetof(RuntimeGraphicsStartupView, presentation) == 0xf4 &&
    offsetof(RuntimeGraphicsStartupView, adapterMode) == 0x19c &&
    offsetof(RuntimeGraphicsStartupView, settings) == 0x1c8 &&
    offsetof(RuntimeGraphicsStartupView, skipRefreshChange) == 0x57c &&
    offsetof(RuntimeGraphicsStartupView, caps) == 0x59c) ? 1 : -1];

inline RuntimeGraphicsStartupView &Graphics()
{
    return reinterpret_cast<RuntimeGraphicsStartupView &>(g_MainRuntime);
}

inline IDirect3D9 *Direct3D()
{
    return static_cast<IDirect3D9 *>(g_MainRuntime.d3dInterface);
}

inline IDirect3DDevice9 *Device()
{
    return static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice);
}

// Configuration and runtime rendering bits used by the native startup path.
enum GraphicsStartupFlags
{
    PreferReducedColor = 1,
    ForceReferenceDevice = 2,
    RuntimeHardwareVertex = 1,
    RuntimeD3DStarted = 2,
    RuntimeFullColorTextures = 4,
    WindowFixedStep = 0x10
};

}

extern const char g_RuntimeGraphicsUnexpectedRefresh[] = "\x83\x8a\x83t\x83\x8c\x83\x62\x83V\x83\x85\x83\x8c\x81[\x83g\x82\xaa"
    "60Hz\x82\xc5\x82\xcd\x82\xa0\x82\xe8\x82\xdc\x82\xb9\x82\xf1\r\n";
extern const char g_RuntimeGraphicsDefaultColorDepth[] = "\x8f\x89\x89\xf1\x8bN\x93\xae\x81\x41\x89\xe6\x96\xca\x82\xf0 32Bits "
    "\x82\xc5\x8f\x89\x8a\xfa\x89\xbb\x82\xb5\x82\xdc\x82\xb5\x82\xbd\r\n";
extern const char g_RuntimeGraphicsChangeRefresh[] = "\x83\x8a\x83t\x83\x8c\x83\x62\x83V\x83\x85\x83\x8c\x81[\x83g\x82\xf0"
    "60Hz\x82\xc9\x95\xcf\x8dX\x82\xf0\x8e\x8e\x82\xdd\x82\xdc\x82\xb7\r\n";
extern const char g_RuntimeGraphicsTryAsynchronous[] = "VSync\x94\xf1\x93\xaf\x8a\xfa\x89\xc2\x94\x5c\x82\xa9\x82\xc7\x82\xa4\x82\xa9"
    "\x82\xf0\x8e\x8e\x82\xdd\x82\xdc\x82\xb7\r\n";
extern const char g_RuntimeGraphicsNoHardwareVertex[] = "T&L HAL \x82\xcd\x8eg\x97p\x82\xc5\x82\xab\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc5\x82\xb7\r\n";
extern const char g_RuntimeGraphicsNoHal[] = "HAL \x82\xe0\x8eg\x97p\x82\xc5\x82\xab\x82\xc8\x82\xa2\x82\xe6\x82\xa4\x82\xc5\x82\xb7\r\n";
extern const char g_RuntimeGraphicsRefreshChangeFailed[] = "\x83\x8a\x83t\x83\x8c\x83\x62\x83V\x83\x85\x83\x8c\x81[\x83g"
    "\x82\xaa\x95\xcf\x8dX\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1\r\n";
extern const char g_RuntimeGraphicsDeviceCreationFailed[] = "Direct3D \x82\xcc\x8f\x89\x8a\xfa\x89\xbb\x82\xc9\x8e\xb8\x94s\x81\x41"
    "\x82\xb1\x82\xea\x82\xc5\x82\xcd\x83Q\x81[\x83\x80\x82\xcd\x8fo\x97\x88\x82\xdc\x82\xb9\x82\xf1\r\n";
extern const char g_RuntimeGraphicsUsingReference[] = "REF \x82\xc5\x93\xae\x8d\xec\x82\xb5\x82\xdc\x82\xb7\x82\xaa\x81\x41"
    "\x8f\x64\x82\xb7\x82\xac\x82\xc4\x8b\xb0\x82\xe7\x82\xad\x83Q\x81[\x83\x80\x82\xc9\x82\xc8\x82\xe8\x82\xdc\x82\xb9\x82\xf1...\r\n";
extern const char g_RuntimeGraphicsUsingHal[] = "HAL \x82\xc5\x93\xae\x8d\xec\x82\xb5\x82\xdc\x82\xb7\r\n";
extern const char g_RuntimeGraphicsUsingHardwareVertex[] = "T&L HAL \x82\xc5\x93\xae\x8d\xec\x82\xb5\x82\xdc\x81`\x82\xb7\r\n";
extern const char g_RuntimeGraphicsEmulateAdd[] = "D3DTEXOPCAPS_ADD \x82\xf0\x83T\x83|\x81[\x83g\x82\xb5\x82\xc4\x82\xa2\x82\xdc\x82\xb9\x82\xf1\x81\x41"
    "\x90\x46\x89\xc1\x8eZ\x83G\x83~\x83\x85\x83\x8c\x81[\x83g\x83\x82\x81[\x83h\x82\xc5\x93\xae\x8d\xec\x82\xb5\x82\xdc\x82\xb7\r\n";
extern const char g_RuntimeGraphicsSmallTextures[] = "512 \x88\xc8\x8f\xe3\x82\xcc\x83\x65\x83N\x83X\x83`\x83\x83\x82\xf0"
    "\x83T\x83|\x81[\x83g\x82\xb5\x82\xc4\x82\xa2\x82\xdc\x82\xb9\x82\xf1\x81\x42\x96w\x82\xc7\x82\xcc"
    "\x8aG\x82\xaa\x83{\x83P\x82\xc4\x95\x5c\x8e\xa6\x82\xb3\x82\xea\x82\xdc\x82\xb7\x81\x42\r\n";
extern const char g_RuntimeGraphicsReducedColor[] = "D3DFMT_A8R8G8B8 \x82\xf0\x83T\x83|\x81[\x83g\x82\xb5\x82\xc4\x82\xa2\x82\xdc\x82\xb9\x82\xf1\x81\x41"
    "\x8c\xb8\x90\x46\x83\x82\x81[\x83h\x82\xc5\x93\xae\x8d\xec\x82\xb5\x82\xdc\x82\xb7\r\n";

int CreateRuntimeGraphicsDevice()
{
    bool checkTextureFormat = true;
    D3DPRESENT_PARAMETERS presentation;
    memset(&presentation, 0, sizeof(presentation));
    D3DDISPLAYMODE mode;
    Direct3D()->GetAdapterDisplayMode(D3DADAPTER_DEFAULT, &mode);
    Graphics().adapterMode = mode;
    ReplaySettingsSnapshotView &settings = Graphics().settings;

    if (settings.value1d && mode.RefreshRate != 60)
    {
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeGraphicsUnexpectedRefresh);
        g_RuntimeWindowFlags &= ~WindowFixedStep;
    }
    if (!settings.value1d)
    {
        if (settings.flags38 & PreferReducedColor)
        {
            presentation.BackBufferFormat = D3DFMT_R5G6B5;
            settings.value1a = 1;
        }
        else if (settings.value1a == 0xff)
        {
            presentation.BackBufferFormat = D3DFMT_X8R8G8B8;
            settings.value1a = 0;
            AppendLog(&g_RuntimeLog.buffer, g_RuntimeGraphicsDefaultColorDepth);
        }
        else
        {
            presentation.BackBufferFormat = settings.value1a ? D3DFMT_R5G6B5 : D3DFMT_X8R8G8B8;
        }

        if (reinterpret_cast<RuntimeEntryPathsView &>(g_RuntimePacing).alternateLaunchPath)
            Graphics().skipRefreshChange = 1;
        if (!Graphics().skipRefreshChange)
        {
            presentation.FullScreen_RefreshRateInHz = 60;
            if (g_RuntimeWindowFlags & WindowFixedStep)
                presentation.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;
            else
                presentation.PresentationInterval = settings.value23 == 3 ? D3DPRESENT_INTERVAL_IMMEDIATE : D3DPRESENT_INTERVAL_ONE;
            AppendLog(&g_RuntimeLog.buffer, g_RuntimeGraphicsChangeRefresh);
            presentation.SwapEffect = D3DSWAPEFFECT_DISCARD;
        }
        else
        {
            presentation.FullScreen_RefreshRateInHz = 0;
            presentation.SwapEffect = D3DSWAPEFFECT_DISCARD;
            presentation.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;
            AppendLog(&g_RuntimeLog.buffer, g_RuntimeGraphicsTryAsynchronous);
        }
    }
    else
    {
        presentation.BackBufferFormat = mode.Format;
        presentation.SwapEffect = D3DSWAPEFFECT_DISCARD;
        presentation.PresentationInterval = ((g_RuntimeWindowFlags & WindowFixedStep) || settings.value23 == 3 ||
            mode.RefreshRate != 60) ? D3DPRESENT_INTERVAL_IMMEDIATE : D3DPRESENT_INTERVAL_ONE;
        presentation.Windowed = TRUE;
    }

    g_MainRuntime.flags |= RuntimeD3DStarted;
    presentation.BackBufferWidth = 640;
    presentation.BackBufferHeight = 480;
    presentation.EnableAutoDepthStencil = TRUE;
    presentation.AutoDepthStencilFormat = D3DFMT_D16;
    presentation.Flags = D3DPRESENTFLAG_LOCKABLE_BACKBUFFER;
    Graphics().tryRefreshChange = 1;
    BOOL retrying = FALSE;
    IDirect3DDevice9 **deviceSlot = reinterpret_cast<IDirect3DDevice9 **>(&g_MainRuntime.d3dDevice);
    for (;;)
    {
        if (settings.flags38 & ForceReferenceDevice)
            goto referenceDevice;
        if (FAILED(Direct3D()->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL,
            g_RuntimePacing.window, D3DCREATE_HARDWARE_VERTEXPROCESSING, &presentation, deviceSlot)))
        {
            if (retrying)
                AppendLog(&g_RuntimeLog.buffer, g_RuntimeGraphicsNoHardwareVertex);
            if (FAILED(Direct3D()->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL,
                g_RuntimePacing.window, D3DCREATE_SOFTWARE_VERTEXPROCESSING, &presentation, deviceSlot)))
            {
                if (retrying)
                    AppendLog(&g_RuntimeLog.buffer, g_RuntimeGraphicsNoHal);
                goto referenceDevice;
            }
            AppendLog(&g_RuntimeLog.buffer, g_RuntimeGraphicsUsingHal);
            g_MainRuntime.flags &= ~RuntimeHardwareVertex;
            break;
        }
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeGraphicsUsingHardwareVertex);
        g_MainRuntime.flags |= RuntimeHardwareVertex;
        break;
referenceDevice:
        if (FAILED(Direct3D()->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_REF,
            g_RuntimePacing.window, D3DCREATE_SOFTWARE_VERTEXPROCESSING, &presentation, deviceSlot)))
        {
            if (!Graphics().skipRefreshChange)
            {
                AppendLog(&g_RuntimeLog.buffer, g_RuntimeGraphicsRefreshChangeFailed);
                presentation.FullScreen_RefreshRateInHz = 0;
                Graphics().tryRefreshChange = 0;
                retrying = TRUE;
            }
            else if (presentation.PresentationInterval == D3DPRESENT_INTERVAL_ONE)
            {
                presentation.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;
            }
            else
            {
                AppendErrorLog(&g_RuntimeLog, g_RuntimeGraphicsDeviceCreationFailed);
                if (g_MainRuntime.d3dInterface)
                {
                    Direct3D()->Release();
                    g_MainRuntime.d3dInterface = 0;
                }
                return 1;
            }
        }
        else
        {
            AppendLog(&g_RuntimeLog.buffer, g_RuntimeGraphicsUsingReference);
            g_MainRuntime.flags &= ~RuntimeHardwareVertex;
            checkTextureFormat = false;
            break;
        }
    }
    CameraVector eye;
    eye.x = 320.0f;
    eye.y = -240.0f;
    Graphics().presentation = presentation;
    // Narrow the positive distance before negating it, as on the x87 path.
    volatile float eyeDistance = static_cast<float>(240.0 / CameraTangent(0.2617993950843811f));
    eye.z = -eyeDistance;
    CameraVector at;
    at.x = 320.0f;
    at.y = -240.0f;
    at.z = 0.0f;
    CameraVector up;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    D3DXMatrixLookAtLH(&Graphics().view, &eye, &at, &up);
    D3DXMatrixPerspectiveFovLH(&Graphics().projection, 0.5235987901687622f, 1.3333333730697632f, 100.0f, 10000.0f);
    Device()->SetTransform(D3DTS_VIEW, &Graphics().view);
    Device()->SetTransform(D3DTS_PROJECTION, &Graphics().projection);
    Device()->GetViewport(&Graphics().viewport);
    Device()->GetDeviceCaps(&Graphics().caps);
    if (!(Graphics().caps.TextureOpCaps & D3DTEXOPCAPS_ADD))
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeGraphicsEmulateAdd);
    if (Graphics().caps.MaxTextureWidth <= 256)
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeGraphicsSmallTextures);
    if (!(settings.flags38 & PreferReducedColor) && checkTextureFormat)
    {
        if (Direct3D()->CheckDeviceFormat(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, presentation.BackBufferFormat,
            0, D3DRTYPE_TEXTURE, D3DFMT_A8R8G8B8) == D3D_OK)
            g_MainRuntime.flags |= RuntimeFullColorTextures;
        else
        {
            g_MainRuntime.flags &= ~RuntimeFullColorTextures;
            settings.flags38 |= PreferReducedColor;
            AppendLog(&g_RuntimeLog.buffer, g_RuntimeGraphicsReducedColor);
        }
    }
    InitializeRuntimeDeviceState();
    InitializeRuntimeViewport();
    g_RuntimePacing.quitRequested = FALSE;
    Graphics().unknown584 = 0;
    return 0;
}

void InitializeRuntimeViewport()
{
    if (g_AnimationManager)
        reinterpret_cast<AnimationDrawBatchView *>(g_AnimationManager)->Flush();
    D3DVIEWPORT9 &viewport = Graphics().viewport;
    viewport.MinZ = 0.0f;
    viewport.X = 0;
    viewport.Y = 0;
    viewport.MaxZ = 1.0f;
    viewport.Width = 640;
    viewport.Height = 480;
    Device()->SetViewport(&viewport);
    PrimeDeviceBackBuffers();
}
