// Actual no-argument device-state owner; this anchor diagnostic is not run.
#include "RuntimeDeviceState.hpp"

extern "C" void __stdcall RuntimeDeviceStateProbe()
{
    InitializeRuntimeDeviceState();
}
