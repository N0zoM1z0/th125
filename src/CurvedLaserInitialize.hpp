#pragma once
#include "CurvedLaserCapture.hpp"

struct CurvedLaserInitializationView : CurvedLaserCaptureView
{
    int Initialize(const CurvedLaserConfigView *config);
};
