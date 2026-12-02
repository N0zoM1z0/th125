#include "PlayerPhotoUpdate.hpp"
extern "C" int (__stdcall *g_PlayerPhotoUpdateEntry)(PhotoCameraView *) = UpdatePlayerPhoto;
extern "C" int __stdcall PlayerPhotoUpdateProbe(PhotoCameraView *camera)
{
    return UpdatePlayerPhoto(camera);
}
