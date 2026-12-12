#include "RuntimeFrameTimingLifecycle.hpp"

extern "C" RuntimeFrameTimingOwner *RuntimeFrameTimingLifecycleProbe()
{
    ReleaseRuntimeFrameTiming();
    return CreateRuntimeFrameTiming();
}
