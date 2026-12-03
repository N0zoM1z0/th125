#include "StraightLaserConstruct.hpp"
#include <new>

namespace
{
struct LaserFactoryManagerView
{
    unsigned char unknown000[0x464];
    LaserDataCaptureView *tail;
    int count;
    unsigned int nextId;
};
}

struct PlayerCameraLaserScoreView;
extern PlayerCameraLaserScoreView *g_PlayerCameraLaserScore;

int __stdcall CreateLaser(int kind, void *config)
{
    LaserFactoryManagerView *manager = reinterpret_cast<LaserFactoryManagerView *>(g_PlayerCameraLaserScore);
    if (manager->count >= 256) return 0;
    if (static_cast<int>(++manager->nextId) < 0x10000)
        manager->nextId = 0x10000;

    LaserDataCaptureView *laser;
    switch (kind)
    {
    case 0:
        {
            void *storage = ::operator new(sizeof(LineLaserView));
            laser = storage ? &(new (storage) LineLaserView)->base : 0;
        }
        break;
    case 1:
        {
            void *storage = ::operator new(sizeof(InfiniteLaserView));
            laser = storage ? &(new (storage) InfiniteLaserView)->base : 0;
        }
        break;
    case 2:
        {
            void *storage = ::operator new(sizeof(CurvedLaserCaptureView));
            laser = storage ? &(new (storage) CurvedLaserCaptureView)->base : 0;
        }
        break;
    default:
        return manager->nextId;
    }

    laser->id = manager->nextId;
    LaserDataCaptureView *previous = manager->tail;
    laser->previous = previous;
    previous->next = laser;
    ++manager->count;
    manager->tail = laser;
    typedef void (__thiscall *Initialize)(LaserDataCaptureView *, void *);
    reinterpret_cast<Initialize>(laser->vtable->initialize)(laser, config);
    return manager->nextId;
}
