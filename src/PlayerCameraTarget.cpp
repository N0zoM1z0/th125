#include "PlayerCameraUpdate.hpp"
#include <math.h>
#include "AnimationVmLookup.hpp"

int __stdcall PlayerCameraTargetOutsideField(const CameraVector *position,
    float horizontalMargin, float verticalMargin);
int __stdcall PlayerCameraFrameContainsCircle(float x, float y, float width, float height,
    float angle, float pointX, float pointY, float radius);
float __stdcall GetPlayerCameraTargetHealth(PlayerCameraEnemyView *enemy);

namespace
{
struct CameraTargetEnemyView
{
    unsigned char unknown000[0x11f4];
    CameraVector position;
    unsigned char unknown1200[0x12a0 - 0x1200];
    AnimationVmId animationId;
    unsigned char unknown12a4[0x39b0 - 0x12a4];
    int hasHealth;
    float health;
    unsigned char unknown39b8[8];
    int maximumHealth;
    unsigned int flags;
};
struct CameraTargetManagerView
{
    unsigned char unknown000[0x54];
    CameraTargetEnemyView *targets[8];
};
typedef char CameraTargetIdOffset[(offsetof(CameraTargetEnemyView,animationId)==0x12a0)?1:-1];
typedef char CameraTargetHealthOffset[(offsetof(CameraTargetEnemyView,health)==0x39b4)?1:-1];
typedef char CameraTargetFlagsOffset[(offsetof(CameraTargetEnemyView,flags)==0x39c4)?1:-1];

static __forceinline AnimationVmView *FindTargetAnimation(AnimationVmId *id)
{
    AnimationVmView *vm = FindAnimationVm(g_AnimationManager, *id);
    if (!vm) id->value = 0;
    return vm;
}
}

// Remaining health of a boss target as a fraction, or zero without a gauge.
float __stdcall GetPlayerCameraTargetHealth(PlayerCameraEnemyView *target)
{
    CameraTargetEnemyView *enemy = reinterpret_cast<CameraTargetEnemyView *>(target);
    float ratio = enemy->hasHealth ? enemy->health / enemy->maximumHealth : 0.0f;
    return ratio;
}

int __stdcall PlayerCameraHasTarget(PlayerCameraUpdateView *camera,
    float *distance, float *health, CameraVector *position, CameraVector *size)
{
    float nearest = 998001.0f, highestHealth = 0.0f;
    int count = 0;
    CameraTargetManagerView *manager = reinterpret_cast<CameraTargetManagerView *>(g_PlayerCameraEnemies);
    for (int i = 0; i < 8; ++i)
    {
        CameraTargetEnemyView *enemy = manager->targets[i];
        if (!enemy || (enemy->flags & 0x20) || (enemy->flags & 0x1000)) continue;
        if (PlayerCameraTargetOutsideField(&enemy->position, 8.0f, 8.0f)) continue;
        if (!PlayerCameraFrameContainsCircle(camera->center.x, camera->center.y,
            camera->extent.x, camera->extent.y, camera->angle,
            enemy->position.x, enemy->position.y, 8.0f)) continue;
        if (position) *position = enemy->position;
        if (size)
        {
            enemy = manager->targets[i];
            size->x = FindTargetAnimation(&enemy->animationId)->sprite->width;
            enemy = manager->targets[i];
            size->y = FindTargetAnimation(&enemy->animationId)->sprite->height;
        }
        enemy = manager->targets[i];
        double dy = static_cast<double>(enemy->position.y) - camera->center.y;
        double dx = static_cast<double>(enemy->position.x) - camera->center.x;
        float squared = static_cast<float>(dx * dx + dy * dy);
        float separation = sqrtf(squared);
        if (separation < nearest) nearest = separation;
        float ratio = enemy->hasHealth ? enemy->health / enemy->maximumHealth : 0.0f;
        if (ratio > 0.0f)
        {
            float targetHealth = GetPlayerCameraTargetHealth(reinterpret_cast<PlayerCameraEnemyView *>(enemy));
            if (highestHealth < targetHealth) highestHealth = targetHealth;
        }
        ++count;
    }
    if (distance) *distance = nearest;
    if (health) *health = highestHealth;
    return count;
}
