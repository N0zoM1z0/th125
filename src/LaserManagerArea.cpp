#include "LaserManagerArea.hpp"
#include "LaserManagerLifecycle.hpp"

namespace
{
struct AreaLaserView;
struct AreaLaserVtable
{
    void *otherMethods[5];
    int (__thiscall *transition)(AreaLaserView *, int, int);
    void *capture;
    int (__thiscall *applyArea)(AreaLaserView *, const CameraVector *, float, unsigned int, int);
};
struct AreaLaserView
{
    const AreaLaserVtable *vtable;
    AreaLaserView *previous, *next;
    int state;
};
typedef char AreaLaserStateOffset[(offsetof(AreaLaserView, state) == 0xc) ? 1 : -1];
typedef char AreaLaserSlotOffset[(offsetof(AreaLaserVtable, applyArea) == 0x1c) ? 1 : -1];
}

int __stdcall ApplyLaserArea(const CameraVector *center, float radius, unsigned int flags)
{
    PlayerCameraLaserScoreView *manager = g_PlayerCameraLaserScore;
    AreaLaserView *laser = reinterpret_cast<AreaLaserView *>(manager->sentinel.next);
    int count = 0;
    manager->photoCenter = *center;
    while (laser)
    {
        AreaLaserView *next = laser->next;
        if (laser->state != 1)
            count += laser->vtable->applyArea(laser, center, radius, flags, 1);
        laser = next;
    }
    return count;
}

int __stdcall TransitionActiveLasers(int emitRewards)
{
    for (AreaLaserView *laser = reinterpret_cast<AreaLaserView *>(g_PlayerCameraLaserScore->sentinel.next); laser;)
    {
        AreaLaserView *next = laser->next;
        if (laser->state != 1)
            laser->vtable->transition(laser, emitRewards, 0);
        laser = next;
    }
    return 1;
}
