#pragma once
#include "StraightLaserConstruct.hpp"

struct InfiniteLaserInitializationView : InfiniteLaserView
{
    int Initialize(const InfiniteLaserConfigView *config);
};
