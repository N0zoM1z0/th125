#include "LineLaserInitialize.hpp"
#include "BulletSoundQueue.hpp"

typedef int (LineLaserInitializationView::*LineInitializeSlot)(const LineLaserConfigView *);
LineInitializeSlot volatile g_LineInitializeSlot = &LineLaserInitializationView::Initialize;

extern "C" int __stdcall LineLaserInitializeProbe(LineLaserInitializationView *laser,
    const LineLaserConfigView *config)
{
    return (laser->*g_LineInitializeSlot)(config);
}
