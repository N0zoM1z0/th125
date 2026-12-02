#include "PlayerCameraShotResult.hpp"

struct PlayerCameraLaserScoreView;
extern PlayerCameraLaserScoreView *g_PlayerCameraLaserScore;

namespace
{
struct NearbyCameraLaserView;
struct NearbyCameraLaserVtable
{
    void *unknown000[10];
    int (__thiscall *nearby)(NearbyCameraLaserView *, const CameraVector *, float);
};
struct NearbyCameraLaserView
{
    const NearbyCameraLaserVtable *vtable;
    unsigned char unknown004[4];
    NearbyCameraLaserView *next;
    int state;
};
struct NearbyCameraLaserManagerView
{
    unsigned char unknown000[0x18];
    NearbyCameraLaserView *head;
};
typedef char NearbyCameraLaserMethodOffset[(offsetof(NearbyCameraLaserVtable,nearby)==0x28)?1:-1];
typedef char NearbyCameraLaserNextOffset[(offsetof(NearbyCameraLaserView,next)==8)?1:-1];
}

int __stdcall CountNearbyPlayerCameraLaserPoints(const CameraVector *position, float radius)
{
    NearbyCameraLaserManagerView *manager = reinterpret_cast<NearbyCameraLaserManagerView *>(g_PlayerCameraLaserScore);
    int count = 0;
    for (NearbyCameraLaserView *laser = manager->head; laser; )
    {
        NearbyCameraLaserView *next = laser->next;
        if (laser->state != 1) count += laser->vtable->nearby(laser, position, radius);
        laser = next;
    }
    return count;
}
