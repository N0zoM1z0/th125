#include "RuntimeSurfaces.hpp"

extern "C" void __stdcall RuntimeSurfacesProbe(MainRuntimeView *runtime)
{
    ReleaseRuntimeSurfaces();
    EnsureRuntimeSurfaces(runtime);
}
