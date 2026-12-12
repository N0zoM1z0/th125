#include "LineLaserPhoto.hpp"

typedef int (LineLaserPhotoView::*LinePhotoSlot)(const CameraVector *, const CameraVector *, float, int, int, int *);
LinePhotoSlot volatile g_LineLaserLinePhotoSlot = &LineLaserPhotoView::ScorePhoto;

extern "C" int __stdcall LineLaserPhotoProbe(LineLaserPhotoView *laser,
    const CameraVector *center, const CameraVector *extent, float angle,
    int rewards, int respectProtection, int *blocked)
{
    return (laser->*g_LineLaserLinePhotoSlot)(center, extent, angle, rewards, respectProtection, blocked);
}
