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

// TH095's Float3 arithmetic: the rotated corner plus the frame's screen centre.
struct CameraMoveVector : CameraVector
{
    CameraMoveVector(float xValue, float yValue, float zValue) { x = xValue; y = yValue; z = zValue; }
    CameraMoveVector operator+(const CameraMoveVector &other) const
    {
        return CameraMoveVector(x + other.x, y + other.y, z + other.z);
    }
};

static __forceinline CameraMoveVector CameraCorner(float x, float y, float angle,
    const CameraMoveVector &center)
{
    float cosine = cosf(angle);
    float sine = sinf(angle);
    CameraMoveVector rotated(x * cosine - y * sine, cosine * y + x * sine, 0.0f);
    return rotated + center;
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
    else direction = (static_cast<unsigned char>(input) >> 4) & 4;
    float stepX = static_cast<float>(g_PlayerCameraDirections[direction].x);
    float stepY = static_cast<float>(g_PlayerCameraDirections[direction].y);
    if (g_GameState.playerCharacter == 0)
    {
        stepX = (direction >= 5 ? 2.3334749f : 3.3f) * stepX;
        stepY = (direction >= 5 ? 2.3334749f : 3.3f) * stepY;
    }
    else
    {
        stepX = (direction >= 5 ? 0.70711356f : 1.0f) * stepX;
        stepY = (direction >= 5 ? 0.70711356f : 1.0f) * stepY;
    }
    camera->center.x += stepX;
    camera->center.y += stepY;
    if (camera->center.x < -184.0f) camera->center.x = -184.0f;
    else if (camera->center.x > 184.0f) camera->center.x = 184.0f;
    if (camera->center.y < 32.0f) camera->center.y = 32.0f;
    else if (camera->center.y > 432.0) camera->center.y = 432.0f;

    CameraMoveLimitsView *limits = reinterpret_cast<CameraMoveLimitsView *>(camera);
    camera->extent.x = (limits->width0 - limits->width1) * camera->charge + limits->width1;
    camera->extent.y = (limits->height0 - limits->height1) * camera->charge + limits->height1;
    camera->extent.z = 0.0f;
    CameraMoveVector center(static_cast<float>(camera->center.x + 128.0 + 192.0),
        static_cast<float>(camera->center.y + 16.0), 0.0f);
    CameraMoveVector corner = CameraCorner(static_cast<float>(camera->extent.x * 0.5),
        static_cast<float>(-camera->extent.y * 0.5), camera->angle, center);
    AnimationManagerView *manager = g_AnimationManager;
    StoreCameraCorner(camera, manager, 2, corner);
    corner = CameraCorner(static_cast<float>(-camera->extent.x * 0.5),
        static_cast<float>(-camera->extent.y * 0.5), camera->angle, center);
    StoreCameraCorner(camera, manager, 3, corner);
    corner = CameraCorner(static_cast<float>(camera->extent.x * 0.5),
        static_cast<float>(camera->extent.y * 0.5), camera->angle, center);
    StoreCameraCorner(camera, manager, 4, corner);
    corner = CameraCorner(static_cast<float>(-camera->extent.x * 0.5),
        static_cast<float>(camera->extent.y * 0.5), camera->angle, center);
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
    CameraVector position;
    position.x = static_cast<float>(camera->center.x + 128.0 + 192.0);
    position.y = static_cast<float>(camera->center.y + 16.0);
    position.z = camera->center.z;
    vm = FindAnimationVm(manager, camera->animationIds[6]);
    if (vm) reinterpret_cast<CreatedAnimationVmView *>(vm)->position = position;
}
