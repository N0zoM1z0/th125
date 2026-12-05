#include "RuntimeDeviceState.hpp"
#include "MainRuntime.hpp"
#include "AnimationRuntime.hpp"
#include <d3d9.h>

namespace
{
// Render-state cache of the animation manager rooted at g_AnimationManager.
struct DeviceStateCacheView
{
    unsigned char unknown000[0x4bd644];
    void *texture;
    unsigned char blend, unknown4bd649, geometry, unknown4bd64b;
    unsigned char unknown4bd64c;
};
typedef char DeviceStateTextureOffset[(offsetof(DeviceStateCacheView, texture) == 0x4bd644) ? 1 : -1];
typedef char DeviceStateBlendOffset[(offsetof(DeviceStateCacheView, blend) == 0x4bd648) ? 1 : -1];
typedef char DeviceStateLastOffset[(offsetof(DeviceStateCacheView, unknown4bd64c) == 0x4bd64c) ? 1 : -1];

__forceinline IDirect3DDevice9 *Device()
{
    return static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice);
}
__forceinline DWORD FloatState(float value)
{
    return *reinterpret_cast<const DWORD *>(&value);
}
}

// Default fixed-function state after device creation or reset; the cached
// manager state is invalidated so the next draw re-applies blend and texture.
void __cdecl InitializeRuntimeDeviceState()
{
    Device()->SetRenderState(D3DRS_ZENABLE, D3DZB_TRUE);
    Device()->SetRenderState(D3DRS_LIGHTING, FALSE);
    Device()->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
    Device()->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    Device()->SetRenderState(D3DRS_SHADEMODE, D3DSHADE_GOURAUD);
    Device()->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
    Device()->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
    Device()->SetRenderState(D3DRS_ZFUNC, D3DCMP_ALWAYS);
    Device()->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
    Device()->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
    Device()->SetRenderState(D3DRS_ALPHAREF, 1);
    Device()->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATEREQUAL);
    Device()->SetRenderState(D3DRS_FOGENABLE, TRUE);
    Device()->SetRenderState(D3DRS_FOGDENSITY, FloatState(1.0f));
    Device()->SetRenderState(D3DRS_FOGTABLEMODE, D3DFOG_NONE);
    Device()->SetRenderState(D3DRS_FOGVERTEXMODE, D3DFOG_LINEAR);
    Device()->SetRenderState(D3DRS_FOGCOLOR, 0xffa0a0a0);
    Device()->SetRenderState(D3DRS_FOGSTART, FloatState(1000.0f));
    Device()->SetRenderState(D3DRS_FOGEND, FloatState(5000.0f));
    Device()->SetRenderState(D3DRS_MULTISAMPLEANTIALIAS, FALSE);
    Device()->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    Device()->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    Device()->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_TFACTOR);
    Device()->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    Device()->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    Device()->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_TFACTOR);
    Device()->SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);
    Device()->SetTextureStageState(0, D3DTSS_TEXCOORDINDEX, 0);
    Device()->SetSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_NONE);
    Device()->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
    Device()->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
    Device()->SetSamplerState(0, D3DSAMP_ADDRESSW, D3DTADDRESS_CLAMP);
    Device()->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
    Device()->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
    DeviceStateCacheView *cache = reinterpret_cast<DeviceStateCacheView *>(g_AnimationManager);
    if (cache)
    {
        cache->blend = 7;
        cache->unknown4bd649 = 0xff;
        cache->geometry = 0xff;
        cache->texture = 0;
        cache->unknown4bd64c = 0xff;
    }
}
