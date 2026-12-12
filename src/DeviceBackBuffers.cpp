#include "RuntimeScreenshot.hpp"

namespace
{
__forceinline void ClearAndPresentBackBuffer()
{
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->Clear(
        0, 0, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, D3DCOLOR_XRGB(0, 0, 0), 1.0f, 0);
    if (FAILED(static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->Present(0, 0, 0, 0)))
        static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->Reset(&ScreenshotPresentation());
}
}

// Initialize both sides of the swap chain before the first scene draw.
void PrimeDeviceBackBuffers()
{
    ClearAndPresentBackBuffer();
    ClearAndPresentBackBuffer();
}
