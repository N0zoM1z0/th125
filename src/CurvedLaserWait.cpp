#include "CurvedLaserWait.hpp"
#include "StageTimerAdd.hpp"

int CurvedLaserWaitView::Wait()
{
    AddStageTimer(&time, -1.0f);
    if (time.current <= 0)
    {
        activeActions ^= 0x400;
        return 1;
    }
    return 0;
}
