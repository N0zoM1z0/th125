// Compile-only projection path using the interpreter's four packed corners.
#include "AnimationQuadByMode.hpp"
#include "AnimationQuadNormalize.hpp"

extern "C" void __stdcall AnimationQuadByModeProbe(CreatedAnimationVmView *vm,
    CameraVector *quad, AnimationScreenPoint *points)
{
    CalculateAnimationQuadByMode(vm, quad);
    for (int i = 0; i < 4; ++i)
        NormalizeAnimationQuadPoint(&quad[i], &points[i]);
}
