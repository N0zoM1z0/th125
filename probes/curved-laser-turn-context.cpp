#include "CurvedLaserTurn.hpp"
typedef int (CurvedLaserTurnView::*TurnSlot)();
TurnSlot volatile g_CurvedLaserTurnSlot = &CurvedLaserTurnView::TurnAndAccelerate;
extern "C" int __stdcall CurvedLaserTurnProbe(CurvedLaserTurnView *laser)
{
    return (laser->*g_CurvedLaserTurnSlot)();
}
