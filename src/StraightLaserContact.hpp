#pragma once
#include "StraightLaserConstruct.hpp"

struct LineLaserContactView : LineLaserView
{
    int Contact(const CameraVector *center, float radius);
};
struct InfiniteLaserContactView : InfiniteLaserView
{
    int Contact(const CameraVector *center, float radius);
};
