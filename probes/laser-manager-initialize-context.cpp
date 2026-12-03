#include "LaserManagerLifecycle.hpp"
#include "PlayerLifecycle.hpp"
#include "PlayerPhotoLifecycle.hpp"

extern "C" PlayerCameraLaserScoreView *LaserManagerCreateProbe();

// Keep the native player, photo and laser document-load callers in the link.
extern "C" PlayerCameraLaserScoreView *__stdcall LaserManagerInitializeProbe(
    PlayerSystemView *player, PhotoCameraView *photo)
{
    if (player) player->Initialize();
    if (photo) InitializePlayerPhoto(photo);
    return LaserManagerCreateProbe();
}
