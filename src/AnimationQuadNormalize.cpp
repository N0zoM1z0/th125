#include "AnimationQuadNormalize.hpp"

void __stdcall NormalizeAnimationQuadPoint(const CameraVector *point, AnimationScreenPoint *out)
{
    out->x = static_cast<float>(point->x / 640.0);
    out->y = static_cast<float>(point->y / 480.0);
    if (out->x < 0.0f)
        out->x = 0.0f;
    if (out->y < 0.0f)
        out->y = 0.0f;
}
