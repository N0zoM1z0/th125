// Non-runnable compiler context retaining independent camera and batch owners.
#include "../src/RuntimeCameraFlat.hpp"
#include "../src/AnimationBatchRendering.hpp"

extern "C" void __stdcall FlatCameraProbe(RuntimeCameraView *first, RuntimeCameraView *second,
                                          AnimationDrawBatchView *batch)
{
    batch->Flush();
    ApplyFlatCamera(first);
    ApplyFlatCamera(second);
    batch->Flush();
}
