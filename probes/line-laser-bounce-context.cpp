#include "LineLaserBounce.hpp"

extern "C" int __stdcall LineLaserBounceProbe(LineLaserBounceView *laser)
{
    return ReflectLineLaser(laser);
}
