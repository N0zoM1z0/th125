#include "CurvedLaserPhoto.hpp"
#include "LaserManagerLifecycle.hpp"
#include "PlayerCameraUpdate.hpp"
#include "AnimationVmLookup.hpp"
#include "BulletCancel.hpp"
#include "PhotoPointCapture.hpp"

namespace
{
struct PhotoLaserMotion
{
    unsigned char unknown000[0x70];
    float width, speed;
};
struct PhotoLaserTarget
{
    unsigned char unknown000[0x11f4];
    CameraVector position;
    unsigned char unknown1200[0x12a0 - 0x1200];
    AnimationVmId animationId;
};

typedef char PhotoLaserMotionOffset[(offsetof(PhotoLaserMotion, speed) == 0x74) ? 1 : -1];
typedef char PhotoLaserTargetIdOffset[(offsetof(PhotoLaserTarget, animationId) == 0x12a0) ? 1 : -1];

__forceinline AnimationVmView *FindPhotoVm(unsigned int id)
{
    if (!id) return 0;
    for (AnimationVmLinkView *link = g_AnimationManager->active; link; link = link->next)
        if (link->vm->id == static_cast<int>(id)) return link->vm;
    for (AnimationVmLinkView *link = g_AnimationManager->secondary; link; link = link->next)
        if (link->vm->id == static_cast<int>(id)) return link->vm;
    return 0;
}
__forceinline AnimationVmView *FindPhotoAnimation(AnimationVmId *id)
{
    AnimationVmView *vm = FindPhotoVm(id->value);
    if (!vm) id->value = 0;
    return vm;
}
}

// This virtual slot counts photographed curve nodes without removing them.
// The separate blocking test checks each sample against the boss image.
int CurvedLaserPhotoView::ScorePhoto(const CameraVector *center,
    const CameraVector *extent, float angle, int rewards, int respectProtection,
    int *blocked)
{
    if (respectProtection && base.captureGate) return 0;

    PhotoLaserMotion &motion = *reinterpret_cast<PhotoLaserMotion *>(&base);
    int hits = 0;
    const CurvedLaserCapturePointView *point = points;
    int index = 0;
    if (config.pointCount > 0)
    {
        do
        {
            LaserCapturePosition at = point->position;
            if (!*blocked)
            {
                PhotoLaserTarget *target = reinterpret_cast<PhotoLaserTarget *>(g_PlayerCameraEnemies->target);
                AnimationSpriteView *height = FindPhotoAnimation(&target->animationId)->sprite;
                target = reinterpret_cast<PhotoLaserTarget *>(g_PlayerCameraEnemies->target);
                AnimationSpriteView *width = FindPhotoAnimation(&target->animationId)->sprite;
                target = reinterpret_cast<PhotoLaserTarget *>(g_PlayerCameraEnemies->target);
                if (CheckRotatedCaptureCircle(target->position.x, target->position.y,
                        static_cast<float>(width->width * 0.75),
                        static_cast<float>(height->height * 0.75),
                        0.0f, at.x, at.y, 8.0f))
                    *blocked = 1;
            }
            if (CheckRotatedCapturePoint(center->x, center->y, extent->x, extent->y,
                    angle, at.x, at.y))
            {
                ++hits;
                int score = 15;
                if (motion.speed >= 12.0f)
                    score = 45;
                else if (motion.speed >= 4.0f && motion.speed < 12.0f)
                    score = static_cast<int>(((motion.speed - 4.0) * 0.125 * 2.0 + 1.0) * 15.0);
                if (motion.width >= 96.0f)
                    score = static_cast<int>(score + 3.0 + 1.0);
                else if (motion.width >= 16.0f && motion.width < 96.0f)
                    score = static_cast<int>((motion.width - 16.0) / 80.0 * 3.0 + score + 1.0);
                g_PlayerCameraLaserScore->photoPoints += score;
            }
            ++point;
            ++index;
        } while (index < config.pointCount);
    }
    return hits;
}
