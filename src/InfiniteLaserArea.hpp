#pragma once
#include "StraightLaserConstruct.hpp"

struct InfiniteLaserAreaView : InfiniteLaserView
{
    int ApplyArea(const CameraVector *center, float radius, unsigned int flags,
        int respectProtection);
};
