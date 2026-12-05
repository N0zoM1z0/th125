#include "RuntimeCameraPresets.hpp"
#include "MainRuntime.hpp"

// Two-dimensional, gameplay and square cameras; the gameplay and square
// viewports depend on the runtime's windowed-layout flag.
void __stdcall InitializeRuntimeCameras(MainRuntimeView *runtime)
{
    g_RuntimeCamera2D.position = RuntimeCameraPreset(0.0f, 0.0f, 0.0f);
    g_RuntimeCamera2D.direction = RuntimeCameraPreset(0.0f, 0.0f, 0.0f);
    g_RuntimeCamera2D.up = RuntimeCameraPreset(0.0f, 1.0f, 0.0f);
    g_RuntimeCamera2D.fieldOfView = 0.5235987901687622f;
    g_RuntimeCamera2D.viewport.X = 0;
    g_RuntimeCamera2D.viewport.Y = 0;
    g_RuntimeCamera2D.viewport.Width = 640;
    g_RuntimeCamera2D.viewport.Height = 480;
    g_RuntimeCamera2D.viewport.MinZ = 0.0f;
    g_RuntimeCamera2D.viewport.MaxZ = 1.0f;
    g_RuntimeCamera2D.unknown0e4 = 1;
    g_RuntimeCamera2D.eyeOffset = RuntimeCameraPreset(0.0f, 0.0f, 0.0f);
    g_RuntimeCamera3D.position = RuntimeCameraPreset(0.0f, 0.0f, 1000.0f);
    g_RuntimeCamera3D.direction = RuntimeCameraPreset(0.0f, 0.0f, 0.0f);
    g_RuntimeCamera3D.up = RuntimeCameraPreset(0.0f, 1.0f, 0.0f);
    g_RuntimeCamera3D.fieldOfView = 0.5235987901687622f;
    g_RuntimeCamera3D.viewport.MinZ = 0.0f;
    g_RuntimeCamera3D.viewport.MaxZ = 1.0f;
    g_RuntimeCamera3D.unknown0e4 = 0;
    g_RuntimeCamera3D.eyeOffset = RuntimeCameraPreset(0.0f, 0.0f, 0.0f);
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
    g_RuntimeCameraSquare.position = RuntimeCameraPreset(0.0f, 0.0f, 1000.0f);
    g_RuntimeCameraSquare.direction = RuntimeCameraPreset(0.0f, 0.0f, 0.0f);
    g_RuntimeCameraSquare.up = RuntimeCameraPreset(0.0f, 1.0f, 0.0f);
    g_RuntimeCameraSquare.fieldOfView = 0.5235987901687622f;
    g_RuntimeCameraSquare.viewport.MinZ = 0.0f;
    g_RuntimeCameraSquare.viewport.MaxZ = 1.0f;
    g_RuntimeCameraSquare.unknown0e4 = 0;
    g_RuntimeCameraSquare.eyeOffset = RuntimeCameraPreset(0.0f, 0.0f, 0.0f);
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
