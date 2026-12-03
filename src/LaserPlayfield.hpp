#pragma once
#include "BulletTransform.hpp"

struct LaserCapturePosition : BulletVectorView
{
    int OutsidePlayfield(float marginX, float marginY) const;
};
