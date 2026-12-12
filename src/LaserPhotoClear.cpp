#include "LaserPhotoClear.hpp"
#include "LaserManagerLifecycle.hpp"

namespace
{
struct PhotoClearLaserView;
struct PhotoClearLaserVtable
{
    void *otherMethods[6];
    int (__thiscall *clear)(PhotoClearLaserView *, const CameraVector *,
        const CameraVector *, float, int, int);
};
struct PhotoClearLaserView
{
    const PhotoClearLaserVtable *vtable;
    PhotoClearLaserView *previous, *next;
    int state;
    unsigned char unknown010[0x7d - 0x10];
    unsigned char active;
};
typedef char PhotoClearActiveOffset[(offsetof(PhotoClearLaserView, active) == 0x7d) ? 1 : -1];
typedef char PhotoClearSlotOffset[(offsetof(PhotoClearLaserVtable, clear) == 0x18) ? 1 : -1];
}

// Retire only live laser segments intersecting the photographed rectangle.
int __stdcall ClearLasersInPhoto(const CameraVector *center, const CameraVector *size, float angle)
{
    PlayerCameraLaserScoreView *manager = g_PlayerCameraLaserScore;
    PhotoClearLaserView *laser = reinterpret_cast<PhotoClearLaserView *>(manager->sentinel.next);
    manager->photoCenter = *center;
    manager->photoExtent = *size;
    int total = 0;
    while (laser)
    {
        PhotoClearLaserView *next = laser->next;
        if (laser->state != 1 && laser->active)
            total += laser->vtable->clear(laser, center, size, angle, 1, 1);
        laser = next;
    }
    return total;
}
