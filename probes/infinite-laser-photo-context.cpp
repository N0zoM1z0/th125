#include "InfiniteLaserPhoto.hpp"

typedef int (InfiniteLaserPhotoView::*PhotoSlot)(const CameraVector *, const CameraVector *, float, int, int, int *);
PhotoSlot volatile g_InfiniteLaserPhotoSlot = &InfiniteLaserPhotoView::ScorePhoto;

extern "C" int __stdcall InfiniteLaserPhotoProbe(InfiniteLaserPhotoView *laser,
    const CameraVector *center, const CameraVector *extent, float angle,
    int rewards, int respectProtection, int *blocked)
{
    return (laser->*g_InfiniteLaserPhotoSlot)(center, extent, angle, rewards, respectProtection, blocked);
}
