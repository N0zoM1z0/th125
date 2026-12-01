#include "TextSurface.hpp"

extern "C" bool __stdcall TextSurfaceProbe()
{
    InitializeTextResources();
    return ReleaseTextSurface();
}
