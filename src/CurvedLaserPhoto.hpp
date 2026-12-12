#pragma once
#include "CurvedLaserCapture.hpp"

struct CurvedLaserPhotoView : CurvedLaserCaptureView
{
    int ScorePhoto(const CameraVector *center, const CameraVector *extent,
        float angle, int rewards, int respectProtection, int *blocked);
};
