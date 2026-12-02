#include "RuntimeCamera.hpp"
#include "MainRuntime.hpp"

inline CameraVector CameraPosition(float x, float y, float z)
{
    CameraVector result = {x, y, z};
    return result;
}

void __stdcall InitializeRuntimeCameras(MainRuntimeView *runtime)
{
    g_RuntimeCamera2D.position = CameraPosition(0.0f, 0.0f, 0.0f);
    g_RuntimeCamera2D.direction = CameraPosition(0.0f, 0.0f, 0.0f);
    g_RuntimeCamera2D.up = CameraPosition(0.0f, 1.0f, 0.0f);
    g_RuntimeCamera2D.fieldOfView = 0.5235988f;
    g_RuntimeCamera2D.viewport.MinZ = 0.0f;
    g_RuntimeCamera2D.viewport.MaxZ = 1.0f;
    g_RuntimeCamera2D.eyeOffset = CameraPosition(0.0f, 0.0f, 0.0f);
    g_RuntimeCamera2D.viewport.X = 0;
    g_RuntimeCamera2D.viewport.Y = 0;
    g_RuntimeCamera2D.viewport.Width = 640;
    g_RuntimeCamera2D.viewport.Height = 480;
    g_RuntimeCamera2D.unknown0e4 = 1;

    g_RuntimeCamera3D.position = CameraPosition(0.0f, 0.0f, 1000.0f);
    g_RuntimeCamera3D.direction = CameraPosition(0.0f, 0.0f, 0.0f);
    g_RuntimeCamera3D.up = CameraPosition(0.0f, 1.0f, 0.0f);
    g_RuntimeCamera3D.fieldOfView = 0.5235988f;
    g_RuntimeCamera3D.viewport.MinZ = 0.0f;
    g_RuntimeCamera3D.viewport.MaxZ = 1.0f;
    g_RuntimeCamera3D.unknown0e4 = 0;
    g_RuntimeCamera3D.eyeOffset = CameraPosition(0.0f, 0.0f, 0.0f);
    if (runtime->flags & 0x4000)
    {
        g_RuntimeCamera3D.viewport.X = 128;
        g_RuntimeCamera3D.viewport.Y = 16;
        g_RuntimeCamera3D.viewport.Width = 384;
        g_RuntimeCamera3D.viewport.Height = 448;
    }
    else
    {
        g_RuntimeCamera3D.viewport.X = 0;
        g_RuntimeCamera3D.viewport.Y = 0;
        g_RuntimeCamera3D.viewport.Width = 640;
        g_RuntimeCamera3D.viewport.Height = 480;
    }

    g_RuntimeCameraSquare.position = CameraPosition(0.0f, 0.0f, 1000.0f);
    g_RuntimeCameraSquare.direction = CameraPosition(0.0f, 0.0f, 0.0f);
    g_RuntimeCameraSquare.up = CameraPosition(0.0f, 1.0f, 0.0f);
    g_RuntimeCameraSquare.fieldOfView = 0.5235988f;
    g_RuntimeCameraSquare.viewport.MinZ = 0.0f;
    g_RuntimeCameraSquare.viewport.MaxZ = 1.0f;
    g_RuntimeCameraSquare.unknown0e4 = 0;
    g_RuntimeCameraSquare.eyeOffset = CameraPosition(0.0f, 0.0f, 0.0f);
    if (runtime->flags & 0x4000)
    {
        g_RuntimeCameraSquare.viewport.X = 109;
        g_RuntimeCameraSquare.viewport.Y = 0;
        g_RuntimeCameraSquare.viewport.Width = 422;
        g_RuntimeCameraSquare.viewport.Height = 480;
    }
    else
    {
        g_RuntimeCameraSquare.viewport.X = 0;
        g_RuntimeCameraSquare.viewport.Y = 0;
        g_RuntimeCameraSquare.viewport.Width = 512;
        g_RuntimeCameraSquare.viewport.Height = 512;
    }
}
