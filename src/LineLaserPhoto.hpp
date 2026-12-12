#pragma once
#include "StraightLaserConstruct.hpp"

struct LineLaserPhotoView : LineLaserView
{
    int ScorePhoto(const CameraVector *center, const CameraVector *extent,
        float angle, int rewards, int respectProtection, int *blocked);
};
