#pragma once
#include "CameraVector.hpp"

struct LaserRibbonVectorView : CameraVector
{
    void FromAngleMagnitude(float angle, float magnitude);
};
