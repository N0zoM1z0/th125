// Context only, not a claimed owner: the transform program's argument setup
// shows that link-time code generation sees this helper's body and keeps its
// ECX entry. PlayerCameraAngleTowardPlayer (0x436BB0) is the accepted source.
#include "BulletTransform.hpp"
#include "PlayerCameraUpdate.hpp"
#include <math.h>

float __fastcall AimBulletAtPlayer(const BulletVectorView *position)
{
    const CameraVector &player = g_PlayerSystem->position;
    float dx = player.x - position->x;
    float dy = player.y - position->y;
    if (dy == 0.0f && dx == 0.0f) return 1.5707964f;
    __declspec(align(8)) float angle =
        static_cast<float>(atan2(static_cast<double>(dy), static_cast<double>(dx)));
    return angle;
}
