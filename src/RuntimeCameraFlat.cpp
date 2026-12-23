#include "RuntimeCameraFlat.hpp"
#include "AnimationBatchRendering.hpp"
#include "MainRuntime.hpp"

extern "C" D3DMATRIX *WINAPI D3DXMatrixLookAtLH(D3DMATRIX *out,
    const CameraVector *eye, const CameraVector *at, const CameraVector *up);
extern "C" D3DMATRIX *WINAPI D3DXMatrixPerspectiveFovLH(D3DMATRIX *out,
    float fieldOfView, float aspect, float nearPlane, float farPlane);

namespace
{
struct FlatCameraBatchView
{
    unsigned char unknown000[0xb0];
    float scaleX, scaleY;
};
}

void __stdcall ApplyFlatCamera(RuntimeCameraView *camera)
{
    if (g_AnimationManager)
        reinterpret_cast<AnimationDrawBatchView *>(g_AnimationManager)->Flush();

    float centerX = static_cast<float>(camera->viewport.Width) * 0.5;
    float centerY = static_cast<float>(camera->viewport.Height) * 0.5;
    float aspect = static_cast<float>(camera->viewport.Width) /
                   static_cast<float>(camera->viewport.Height);
    CameraVector eye;
    eye.x = centerX;
    eye.y = centerY;
    eye.z = centerY / CameraTangent(0.15707963705062866f);
    CameraVector at;
    at.x = centerX;
    at.y = centerY;
    at.z = 0.0f;
    CameraVector up;
    up.x = 0.0f;
    up.y = -1.0f;
    up.z = 0.0f;
    D3DXMatrixLookAtLH(&camera->view, &eye, &at, &up);
    D3DXMatrixPerspectiveFovLH(&camera->projection, 0.3141592741012573f, aspect, 1.0f, 10000.0f);

    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetTransform(D3DTS_VIEW, &camera->view);
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetTransform(D3DTS_PROJECTION, &camera->projection);
    if (g_AnimationManager)
    {
        FlatCameraBatchView *batch = reinterpret_cast<FlatCameraBatchView *>(g_AnimationManager);
        batch->scaleX = camera->scaleX;
        batch->scaleY = camera->scaleY;
    }
}
