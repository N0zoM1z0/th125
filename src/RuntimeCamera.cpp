#include "RuntimeCamera.hpp"
#include "AnimationBatchRendering.hpp"
#include "MainRuntime.hpp"

extern "C" D3DMATRIX *WINAPI D3DXMatrixLookAtLH(D3DMATRIX *out,
    const CameraVector *eye, const CameraVector *at, const CameraVector *up);
extern "C" D3DMATRIX *WINAPI D3DXMatrixPerspectiveFovLH(D3DMATRIX *out,
    float fieldOfView, float aspect, float nearPlane, float farPlane);
extern "C" CameraVector *WINAPI D3DXVec3Normalize(CameraVector *out,
    const CameraVector *vector);

struct CameraBatchScaleView
{
    unsigned char unknown000[0xb0];
    float scaleX, scaleY;
};

inline CameraVector *CameraCross(CameraVector *out, const CameraVector *a,
    const CameraVector *b)
{
    CameraVector result;
    result.x = a->y * b->z - a->z * b->y;
    result.y = a->z * b->x - a->x * b->z;
    result.z = a->x * b->y - a->y * b->x;
    *out = result;
    return out;
}

void RuntimeCameraView::Apply()
{
    if (g_AnimationManager)
        reinterpret_cast<AnimationDrawBatchView *>(g_AnimationManager)->Flush();
    CameraVector at;
    at.x = direction.x + position.x;
    at.y = direction.y + position.y;
    at.z = direction.z + position.z;
    CameraVector eye;
    eye.x = eyeOffset.x + position.x;
    eye.y = eyeOffset.y + position.y;
    eye.z = eyeOffset.z + position.z;
    D3DXMatrixLookAtLH(&view, &eye, &at, &up);
    D3DXMatrixPerspectiveFovLH(&projection, fieldOfView,
        static_cast<float>(viewport.Width) / static_cast<float>(viewport.Height),
        30.0f, 1800.0f);
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetTransform(D3DTS_VIEW, &view);
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetTransform(D3DTS_PROJECTION, &projection);
    CameraCross(&right, &direction, &up);
    D3DXVec3Normalize(&right, &right);
    if (g_AnimationManager)
    {
        CameraBatchScaleView *batch = reinterpret_cast<CameraBatchScaleView *>(g_AnimationManager);
        batch->scaleX = scaleX;
        batch->scaleY = scaleY;
    }
}
