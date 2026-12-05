// Actual no-argument camera reset owner; this anchor diagnostic is not run.
#include "RuntimeCameraPresets.hpp"

extern "C" void __cdecl RuntimeCameraDefaultsProbe()
{
    SetRuntimeCameraDefaults();
}
