#pragma once
#include "StraightLaserConstruct.hpp"

struct LineLaserAreaView : LineLaserView
{
    int ApplyArea(const CameraVector *center, float radius, unsigned int flags,
        int respectProtection);
};
