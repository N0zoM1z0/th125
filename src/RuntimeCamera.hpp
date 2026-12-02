#pragma once
#include "CameraVector.hpp"
#include <d3d9.h>
#include <stddef.h>

// Partial camera view; complete storage and global placement remain open.
struct RuntimeCameraView
{
    CameraVector position, direction, up, unknown024, right, eyeOffset;
    float fieldOfView;
    D3DMATRIX view, projection;
    D3DVIEWPORT9 viewport;
    unsigned int unknown0e4;
    float scaleX, scaleY;

    void Apply();
};
extern RuntimeCameraView g_RuntimeCamera3D, g_RuntimeCamera2D, g_RuntimeCameraSquare;
extern RuntimeCameraView *g_CurrentRuntimeCamera;
extern int g_RuntimeCameraMode;

typedef char RuntimeCameraViewMatrixOffset[(offsetof(RuntimeCameraView, view) == 0x4c) ? 1 : -1];
typedef char RuntimeCameraViewportOffset[(offsetof(RuntimeCameraView, viewport) == 0xcc) ? 1 : -1];
typedef char RuntimeCameraScaleOffset[(offsetof(RuntimeCameraView, scaleX) == 0xe8) ? 1 : -1];

struct MainRuntimeView;
void __stdcall InitializeRuntimeCameras(MainRuntimeView *runtime);
