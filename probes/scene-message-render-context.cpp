#include "SceneMessageRendering.hpp"
#include "AnimationBatchRendering.hpp"

extern "C" int __stdcall SceneMessageRenderProbe(void *message, int kind,
    const SceneMessageRectView *rectangle, unsigned int color, AnimationDrawBatchView *batch)
{
    DrawSceneMessageRectangle(rectangle, color);
    switch (kind)
    {
    case 0: return DrawSceneMessageBase(message);
    case 2: return DrawSceneMessage2(message);
    case 4: return DrawSceneMessage4(message);
    case 6: return DrawSceneMessage6(message);
    case 7: return DrawSceneMessage7(message);
    }
    batch->Flush();
    return 0;
}
