// Compile-only calls corresponding to the interpreter's projected quad path.
#include "AnimationQuadNormalize.hpp"

extern "C" void __stdcall AnimationQuadNormalizeProbe(const CameraVector *quad, AnimationScreenPoint *out)
{
    NormalizeAnimationQuadPoint(&quad[0], &out[0]);
    NormalizeAnimationQuadPoint(&quad[1], &out[1]);
    NormalizeAnimationQuadPoint(&quad[2], &out[2]);
    NormalizeAnimationQuadPoint(&quad[3], &out[3]);
}
