#pragma once
#include "StraightLaserConstruct.hpp"

struct LineLaserInitializationView : LineLaserView
{
    int Initialize(const LineLaserConfigView *config);
};

int __fastcall LineLaserColorScript(CreatedAnimationVmView *vm, int script);
