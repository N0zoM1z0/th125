#include "LaserPlayerContact.hpp"
#include "PlayerLifecycle.hpp"
#include "SceneLifecycle.hpp"
#include <math.h>
#pragma intrinsic(sin, cos)

void __stdcall BeginPlayerHit(PlayerSystemView *player);

namespace
{
inline float BeamSine(float angle)
{
    float result = static_cast<float>(sin(angle));
    return result;
}

inline float BeamCosine(float angle)
{
    float result = static_cast<float>(cos(angle));
    return result;
}

inline CameraVector *ScaledExtent(CameraVector *out, const CameraVector &extent, double scale)
{
    out->x = static_cast<float>(extent.x * scale);
    out->y = static_cast<float>(extent.y * scale);
    out->z = static_cast<float>(extent.z * scale);
    return out;
}

inline CameraVector *Subtract(CameraVector *out, const CameraVector &center, const CameraVector &extent)
{
    out->x = center.x - extent.x;
    out->y = center.y - extent.y;
    out->z = center.z - extent.z;
    return out;
}

inline CameraVector *Add(CameraVector *out, const CameraVector &center, const CameraVector &extent)
{
    out->x = center.x + extent.x;
    out->y = center.y + extent.y;
    out->z = center.z + extent.z;
    return out;
}
}

int __stdcall ClassifyLaserPlayerContact(const CameraVector *origin, float angle,
    float width, float length)
{
    PlayerSystemView *player = g_PlayerSystem;
    CameraVector relative;
    relative.x = player->position.x - origin->x;
    relative.y = player->position.y - origin->y;
    relative.z = player->position.z - origin->z;
    float rotation = -angle;
    float sine = BeamSine(rotation);
    float cosine = BeamCosine(rotation);
    CameraVector center;
    center.y = relative.y * cosine + relative.x * sine;
    center.x = relative.x * cosine - relative.y * sine;
    center.z = relative.z;

    const CameraVector &extent = player->collisionExtents[0];
    CameraVector scaledMinimum, scaledMaximum, minimum, maximum;
    Subtract(&minimum, center, *ScaledExtent(&scaledMinimum, extent, 16.0));
    Add(&maximum, center, *ScaledExtent(&scaledMaximum, extent, 16.0));
    if (minimum.x > length || minimum.y > width * 0.5 ||
        maximum.x < 0.0f || maximum.y < -width * 0.5)
        return 0;

    minimum.x = center.x - extent.x;
    minimum.y = center.y - extent.y;
    maximum.x = center.x + extent.x;
    maximum.y = center.y + extent.y;
    if (minimum.x > length || minimum.y > width * 0.5 ||
        maximum.x < 0.0f || maximum.y < -width * 0.5)
        return 2;

    if ((g_SceneRefresh && g_SceneRefresh->suppressed) ||
        player->state == 2 || player->state == 3)
        return 0;
    BeginPlayerHit(player);
    return 1;
}
