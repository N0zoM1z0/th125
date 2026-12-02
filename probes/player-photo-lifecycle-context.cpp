#include "PlayerPhotoLifecycle.hpp"
extern "C" int (__stdcall *g_PlayerPhotoInitializationEntry)(PhotoCameraView *)=InitializePlayerPhoto;
extern "C" int __stdcall PlayerPhotoInitializationProbe(PhotoCameraView *camera)
{
    return InitializePlayerPhoto(camera);
}
