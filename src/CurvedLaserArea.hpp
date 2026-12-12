#pragma once
#include "CurvedLaserCapture.hpp"

struct CurvedLaserAreaView : CurvedLaserCaptureView
{
    int ApplyArea(const CameraVector *center, float radius, unsigned int rewards, int respectProtection);
};
