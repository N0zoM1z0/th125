#pragma once
#include "StraightLaserConstruct.hpp"

struct LineLaserAreaView : LineLaserView
{
    int ApplyArea(const CameraVector *center, float radius, unsigned int flags,
        int respectProtection);
    int ClearRectangle(const CameraVector *center, const CameraVector *size,
        float angle, int spawnRewards, int respectProtection);
};
