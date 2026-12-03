#include "AnimationDocumentLifetime.hpp"
#include "LaserManagerLifecycle.hpp"
#include "PlayerLifecycle.hpp"
#include "PlayerPhotoLifecycle.hpp"

extern "C" int __stdcall AnimationTextureProbe(AnimationDocumentView *file,
    AnimationDocumentView *other, int index, AnimationChunkHeaderView *chunk,
    const AnimationSpriteView *sprite);

extern "C" PlayerCameraLaserScoreView *__stdcall AnimationDocumentLoadProbe(
    PlayerSystemView *player, PhotoCameraView *photo, const char *immediate,
    AnimationDocumentView *file, AnimationDocumentView *other, int index,
    AnimationChunkHeaderView *chunk, const AnimationSpriteView *sprite)
{
    if (player) player->Initialize();
    if (photo) InitializePlayerPhoto(photo);
    if (immediate) LoadAnimationDocumentNow(immediate);
    if (file) AnimationTextureProbe(file, other, index, chunk, sprite);
    return CreateLaserManager();
}
