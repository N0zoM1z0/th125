#pragma once
#include "CameraVector.hpp"

// 0 = outside or suppressed, 1 = hit, 2 = outer graze region only.
int __stdcall ClassifyLaserPlayerContact(const CameraVector *center, float angle,
    float width, float length);
