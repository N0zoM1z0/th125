#include "RuntimeCamera.hpp"
extern "C" void __stdcall RuntimeCameraInitializeProbe(MainRuntimeView *runtime)
{
    InitializeRuntimeCameras(runtime);
}
