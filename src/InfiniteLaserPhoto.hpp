#pragma once
#include "StraightLaserConstruct.hpp"

struct InfiniteLaserPhotoView : InfiniteLaserView
{
    int ScorePhoto(const CameraVector *center, const CameraVector *extent,
        float angle, int rewards, int respectProtection, int *blocked);
};
