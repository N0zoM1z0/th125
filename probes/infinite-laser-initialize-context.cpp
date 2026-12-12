#include "InfiniteLaserInitialize.hpp"
#include "BulletSoundQueue.hpp"

typedef int (InfiniteLaserInitializationView::*InfiniteInitializeSlot)(const InfiniteLaserConfigView *);
InfiniteInitializeSlot volatile g_InfiniteInitializeSlot = &InfiniteLaserInitializationView::Initialize;

extern "C" int __stdcall InfiniteLaserInitializeProbe(InfiniteLaserInitializationView *laser,
    const InfiniteLaserConfigView *config)
{
    return (laser->*g_InfiniteInitializeSlot)(config);
}
