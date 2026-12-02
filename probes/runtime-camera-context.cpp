#include "RuntimeCamera.hpp"
#include "DebugTextRendering.hpp"
extern "C" int __stdcall RuntimeCameraProbe(RuntimeCameraView *camera,
    DebugTextManagerView *manager, int pass, int apply)
{
    if (apply)
    {
        camera->Apply();
        return 1;
    }
    return RenderDebugTextPass(manager, pass);
}
