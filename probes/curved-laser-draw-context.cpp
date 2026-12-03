#include "CurvedLaserDraw.hpp"
extern "C" int __stdcall CurvedLaserDrawProbe(CurvedLaserDrawView *laser)
{
    return DrawCurvedLaserRibbon(laser);
}
