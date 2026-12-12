#include "InfiniteLaserProgram.hpp"

typedef void (InfiniteLaserProgramView::*ProgramSlot)();
ProgramSlot volatile g_InfiniteLaserProgramSlot = &InfiniteLaserProgramView::AdvanceProgram;

extern "C" void __stdcall InfiniteLaserProgramProbe(InfiniteLaserProgramView *laser)
{
    (laser->*g_InfiniteLaserProgramSlot)();
}
