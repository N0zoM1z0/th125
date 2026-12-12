#include "CurvedLaserPhoto.hpp"

typedef int (CurvedLaserPhotoView::*PhotoSlot)(const CameraVector *, const CameraVector *, float, int, int, int *);
PhotoSlot volatile g_CurvedLaserPhotoSlot = &CurvedLaserPhotoView::ScorePhoto;

extern "C" int __stdcall CurvedLaserPhotoProbe(CurvedLaserPhotoView *laser,
    const CameraVector *center, const CameraVector *extent, float angle,
    int rewards, int respectProtection, int *blocked)
{
    return (laser->*g_CurvedLaserPhotoSlot)(center, extent, angle, rewards, respectProtection, blocked);
}
