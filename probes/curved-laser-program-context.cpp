#include "CurvedLaserProgram.hpp"

typedef void (CurvedLaserProgramView::*ProgramSlot)();
ProgramSlot volatile g_CurvedLaserProgramSlot = &CurvedLaserProgramView::AdvanceProgram;

extern "C" void __stdcall CurvedLaserProgramProbe(CurvedLaserProgramView *laser)
{
    (laser->*g_CurvedLaserProgramSlot)();
}
