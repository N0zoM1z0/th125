#include "SceneMessageGradient.hpp"

// Diagnostic entry: all five source arguments remain independent inputs.
extern "C" void __stdcall SceneMessageGradientProbe(const SceneMessageRectView *rectangle,
    unsigned int topLeft, unsigned int topRight, unsigned int bottomLeft, unsigned int bottomRight)
{
    DrawSceneMessageGradientRectangle(rectangle, topLeft, topRight, bottomLeft, bottomRight);
}
