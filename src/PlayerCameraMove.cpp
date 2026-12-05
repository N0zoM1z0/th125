#include "PlayerCameraUpdate.hpp"
#include "GameState.hpp"
#include <math.h>
#include "AnimationVmLookup.hpp"

struct PlayerCameraDirection { int x, y; };
extern const PlayerCameraDirection g_PlayerCameraDirections[9] = {
    {0,0}, {0,-1}, {0,1}, {-1,0}, {1,0},
    {-1,-1}, {1,-1}, {-1,1}, {1,1}
};

namespace
{
struct CameraMoveLimitsView
{
    unsigned char unknown000[0x13a0];
    float width0, height0, width1, height1;
};
struct CameraMoveAngleView
{
    unsigned char unknown000[0x2c];
    float angle;
};

static __forceinline CameraVector CameraCorner(float x, float y, float angle,
    float centerX, float centerY)
{
    float cosine = static_cast<float>(cos(angle));
    float sine = static_cast<float>(sin(angle));
    float rotatedX = x * cosine - y * sine;
    float rotatedY = cosine * y + x * sine;
    CameraVector result = {rotatedX + centerX, centerY + rotatedY, 0.0f};
    return result;
}

static __forceinline void StoreCameraCorner(PlayerCameraUpdateView *camera,
    AnimationManagerView *manager, int index, const CameraVector &position)
{
    AnimationVmView *vm = FindAnimationVm(manager, camera->animationIds[index]);
    if (vm) reinterpret_cast<CreatedAnimationVmView *>(vm)->position = position;
    vm = FindAnimationVm(manager, camera->animationIds[index]);
    if (vm)
    {
        float angle = camera->angle;
        vm->flags |= 4;
        reinterpret_cast<CameraMoveAngleView *>(vm)->angle = angle;
    }
}
}

void __stdcall MovePlayerCamera(PlayerCameraUpdateView *camera)
{
    unsigned int input = g_PlayerCameraInput.current;
    int direction;
    if ((input & 0x28) == 0x28) direction = 5;
    else if ((input & 0x30) == 0x30) direction = 7;
    else if ((input & 0x48) == 0x48) direction = 6;
    else if ((input & 0x50) == 0x50) direction = 8;
    else if (input & 0x10) direction = 2;
    else if (input & 8) direction = 1;
    else if (input & 0x20) direction = 3;
    else direction = (input >> 4) & 4;
    float speed;
    if (g_GameState.playerCharacter == 0)
        speed = direction < 5 ? 3.3f : 2.3334749f;
    else speed = direction < 5 ? 1.0f : 0.70711356f;
    float stepX = static_cast<float>(g_PlayerCameraDirections[direction].x) * speed;
    float stepY = static_cast<float>(g_PlayerCameraDirections[direction].y) * speed;
    camera->center.x = camera->center.x + stepX;
    camera->center.y = camera->center.y + stepY;
    if (camera->center.x < -184.0f) camera->center.x = -184.0f;
    else if (camera->center.x > 184.0f) camera->center.x = 184.0f;
    if (camera->center.y < 32.0f) camera->center.y = 32.0f;
    else if (camera->center.y > 432.0) camera->center.y = 432.0f;

    CameraMoveLimitsView *limits = reinterpret_cast<CameraMoveLimitsView *>(camera);
    camera->extent.x = (limits->width0 - limits->width1) * camera->charge + limits->width1;
    camera->extent.y = (limits->height0 - limits->height1) * camera->charge + limits->height1;
    camera->extent.z = 0.0f;
    float centerX = static_cast<float>(camera->center.x + 128.0 + 192.0);
    float centerY = static_cast<float>(camera->center.y + 16.0);
    CameraVector corner = CameraCorner(static_cast<float>(camera->extent.x * 0.5),
        static_cast<float>(-camera->extent.y * 0.5), camera->angle, centerX, centerY);
    AnimationManagerView *manager = g_AnimationManager;
    StoreCameraCorner(camera, manager, 2, corner);
    corner = CameraCorner(static_cast<float>(-camera->extent.x * 0.5),
        static_cast<float>(-camera->extent.y * 0.5), camera->angle, centerX, centerY);
    StoreCameraCorner(camera, manager, 3, corner);
    corner = CameraCorner(static_cast<float>(camera->extent.x * 0.5),
        static_cast<float>(camera->extent.y * 0.5), camera->angle, centerX, centerY);
    StoreCameraCorner(camera, manager, 4, corner);
    corner = CameraCorner(static_cast<float>(-camera->extent.x * 0.5),
        static_cast<float>(camera->extent.y * 0.5), camera->angle, centerX, centerY);
    StoreCameraCorner(camera, manager, 5, corner);
    AnimationVmView *vm = FindAnimationVm(manager, camera->animationIds[6]);
    if (vm)
    {
        float scale = camera->charge + camera->charge;
        vm->flags |= 8;
        CreatedAnimationVmView *created = reinterpret_cast<CreatedAnimationVmView *>(vm);
        created->scale040[0] = scale;
        created->scale040[1] = scale;
    }
    CameraVector position = {
        static_cast<float>(camera->center.x + 128.0 + 192.0),
        static_cast<float>(camera->center.y + 16.0), camera->center.z
    };
    vm = FindAnimationVm(manager, camera->animationIds[6]);
    if (vm) reinterpret_cast<CreatedAnimationVmView *>(vm)->position = position;
}
