#include "AnimationDocumentLifetime.hpp"
#include "LaserManagerLifecycle.hpp"
#include "PlayerLifecycle.hpp"
#include "PlayerPhotoLifecycle.hpp"

extern "C" PlayerCameraLaserScoreView *__stdcall AnimationDocumentLoadProbe(
    PlayerSystemView *player, PhotoCameraView *photo, const char *immediate)
{
    if (player) player->Initialize();
    if (photo) InitializePlayerPhoto(photo);
    if (immediate) LoadAnimationDocumentNow(immediate);
    return CreateLaserManager();
}
