#include "PlayerCameraShotResult.hpp"
#include "BulletCancel.hpp"
#include "AnimationVmLookup.hpp"

int __stdcall PlayerCameraEnemyBoundsOverlap(float x, float y, float width, float height,
    float otherX, float otherY, float otherWidth, float otherHeight);

namespace
{
struct CameraCaptureEnemyView
{
    unsigned char unknown000[0x11f4];
    CameraVector position;
    unsigned char unknown1200[0x1290 - 0x1200];
    float radius;
    unsigned char unknown1294[12];
    AnimationVmId animationId;
    unsigned char unknown12a4[0x39c4 - 0x12a4];
    unsigned int flags;
    unsigned char unknown39c8[0x3a78 - 0x39c8];
    int photoPoints;
};
struct CameraCaptureEnemyLink
{
    CameraCaptureEnemyView *enemy;
    CameraCaptureEnemyLink *next;
};
struct CameraCaptureManagerView
{
    unsigned char unknown000[0x20];
    int photoPoints;
    unsigned char unknown024[0x54 - 0x24];
    CameraCaptureEnemyView *target;
    unsigned char unknown058[0xa0 - 0x58];
    CameraCaptureEnemyLink *head;
};
typedef char CameraCaptureRadiusOffset[(offsetof(CameraCaptureEnemyView,radius)==0x1290)?1:-1];
typedef char CameraCaptureFlagsOffset[(offsetof(CameraCaptureEnemyView,flags)==0x39c4)?1:-1];
typedef char CameraCapturePointsOffset[(offsetof(CameraCaptureEnemyView,photoPoints)==0x3a78)?1:-1];
typedef char CameraCaptureHeadOffset[(offsetof(CameraCaptureManagerView,head)==0xa0)?1:-1];

static __forceinline AnimationVmView *FindCaptureAnimation(AnimationManagerView *manager,
    AnimationVmId *id)
{
    AnimationVmView *vm = FindAnimationVm(manager, *id);
    if (!vm) id->value = 0;
    return vm;
}
}

int __stdcall CapturePlayerCameraEnemies(const CameraVector *center,
    const CameraVector *extent, float angle, int *blocked)
{
    CameraCaptureManagerView *manager = reinterpret_cast<CameraCaptureManagerView *>(g_PlayerCameraEnemies);
    CameraCaptureEnemyLink *link = manager->head;
    int count = 0;
    manager->photoPoints = 0;
    while (link)
    {
        CameraCaptureEnemyLink *next = link->next;
        CameraCaptureEnemyView *enemy = link->enemy;
        unsigned int flags = enemy->flags;
        if (!(flags & 0x20) && !*blocked && !(flags & 0x800000))
        {
            AnimationManagerView *animations = g_AnimationManager;
            if (FindCaptureAnimation(animations, &enemy->animationId) &&
                FindCaptureAnimation(animations, &enemy->animationId)->sprite && manager->target)
            {
                AnimationSpriteView *enemyHeight = FindCaptureAnimation(animations, &enemy->animationId)->sprite;
                AnimationSpriteView *enemyWidth = FindCaptureAnimation(animations, &enemy->animationId)->sprite;
                CameraCaptureEnemyView *target = manager->target;
                AnimationSpriteView *targetHeight = FindCaptureAnimation(animations, &target->animationId)->sprite;
                target = reinterpret_cast<CameraCaptureManagerView *>(g_PlayerCameraEnemies)->target;
                // The width sprite is read only when the argument is built.
                AnimationVmView *targetWidth = FindCaptureAnimation(g_AnimationManager, &target->animationId);
                target = reinterpret_cast<CameraCaptureManagerView *>(g_PlayerCameraEnemies)->target;
                int overlap = PlayerCameraEnemyBoundsOverlap(target->position.x, target->position.y,
                    static_cast<float>(targetWidth->sprite->width * 0.75), static_cast<float>(targetHeight->height * 0.75),
                    enemy->position.x, enemy->position.y,
                    static_cast<float>(enemyWidth->width * 0.75), static_cast<float>(enemyHeight->height * 0.75));
                manager = reinterpret_cast<CameraCaptureManagerView *>(g_PlayerCameraEnemies);
                if (overlap) *blocked = 1;
            }
        }
        if (CheckRotatedCaptureCircle(center->x, center->y, extent->x, extent->y,
            angle, enemy->position.x, enemy->position.y, enemy->radius))
        {
            flags = enemy->flags;
            if (!(flags & 0x1000000) && ((!(flags & 0xa0) && !(flags & 0xc01400)) ||
                ((flags & 0x100) && !(flags & 0x1000)))) ++count;
            manager->photoPoints += enemy->photoPoints;
        }
        link = next;
    }
    return count;
}
