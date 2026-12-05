#include "SceneRendererWorldBuffer.hpp"

// This non-runnable diagnostic image retains both real resource operations.
extern "C" void __stdcall SceneRendererWorldBufferProbe(int operation)
{
    if(operation==0)InitializeSceneRendererWorldBuffer();
    else ReleaseSceneRendererWorldBuffer();
}
