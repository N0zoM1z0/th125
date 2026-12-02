#include "PlayerCameraShotResult.hpp"

struct PlayerCameraLaserScoreView;
extern PlayerCameraLaserScoreView *g_PlayerCameraLaserScore;

namespace
{
struct CameraCaptureLaserView;
struct CameraCaptureLaserVtable
{
    void *unknown000[8];
    int (__thiscall *capture)(CameraCaptureLaserView *, const CameraVector *,
        const CameraVector *, float, int, int, int *);
};
struct CameraCaptureLaserView
{
    const CameraCaptureLaserVtable *vtable;
    unsigned char unknown004[4];
    CameraCaptureLaserView *next;
    int state;
    unsigned char unknown010[0x7d - 0x10];
    unsigned char active;
};
struct CameraCaptureLaserManagerView
{
    unsigned char unknown000[0x18];
    CameraCaptureLaserView *head;
    unsigned char unknown01c[0x470 - 0x1c];
    CameraVector center, extent;
    unsigned char unknown488[4];
    int points;
};
typedef char CameraCaptureLaserMethodOffset[(offsetof(CameraCaptureLaserVtable,capture)==0x20)?1:-1];
typedef char CameraCaptureLaserNextOffset[(offsetof(CameraCaptureLaserView,next)==8)?1:-1];
typedef char CameraCaptureLaserActiveOffset[(offsetof(CameraCaptureLaserView,active)==0x7d)?1:-1];
typedef char CameraCaptureLaserCenterOffset[(offsetof(CameraCaptureLaserManagerView,center)==0x470)?1:-1];
typedef char CameraCaptureLaserPointsOffset[(offsetof(CameraCaptureLaserManagerView,points)==0x48c)?1:-1];
}

int __stdcall CapturePlayerCameraLasers(const CameraVector *center,
    const CameraVector *extent, float angle, int *blocked)
{
    CameraCaptureLaserManagerView *manager = reinterpret_cast<CameraCaptureLaserManagerView *>(g_PlayerCameraLaserScore);
    CameraCaptureLaserView *laser = manager->head;
    int count = 0;
    manager->points = 0;
    manager->center = *center;
    manager->extent = *extent;
    while (laser)
    {
        CameraCaptureLaserView *next = laser->next;
        if (laser->state != 1 && laser->active)
            count += laser->vtable->capture(laser, center, extent, angle, 1, 1, blocked);
        laser = next;
    }
    return count;
}
