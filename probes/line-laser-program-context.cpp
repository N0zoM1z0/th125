#include "LineLaserProgram.hpp"
#include "StageTween.hpp"

typedef void (LineLaserProgramView::*LineProgramSlot)();
LineProgramSlot volatile g_LineProgramSlot = &LineLaserProgramView::AdvanceProgram;

extern "C" void __stdcall LineLaserProgramProbe(LineLaserProgramView *laser, StageTimerView *timer, int frame)
{
    if (laser)
        (laser->*g_LineProgramSlot)();
    SetStageTimer(timer, frame);
}
