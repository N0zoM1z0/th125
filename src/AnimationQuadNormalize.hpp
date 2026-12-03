#pragma once
#include "CameraVector.hpp"

struct AnimationScreenPoint
{
    float x, y;
};

void __stdcall NormalizeAnimationQuadPoint(const CameraVector *point, AnimationScreenPoint *out);
