#include "PlayerCameraUpdate.hpp"
#include <math.h>

// Built as ordinary (non-LTCG) code: __fastcall keeps the vector in ECX and
// the aligned float result gives each helper its own eight-byte frame.

float __fastcall PlayerCameraAngleToPlayer(const CameraVector *position)
{
    const CameraVector &player = g_PlayerSystem->position;
    float dx = position->x - player.x;
    float dy = position->y - player.y;
    if (dy == 0.0f && dx == 0.0f) return 1.5707964f;
    __declspec(align(8)) float angle =
        static_cast<float>(atan2(static_cast<double>(dy), static_cast<double>(dx)));
    return angle;
}

float __fastcall PlayerCameraAngleTowardPlayer(const CameraVector *position)
{
    const CameraVector &player = g_PlayerSystem->position;
    float dx = player.x - position->x;
    float dy = player.y - position->y;
    if (dy == 0.0f && dx == 0.0f) return 1.5707964f;
    __declspec(align(8)) float angle =
        static_cast<float>(atan2(static_cast<double>(dy), static_cast<double>(dx)));
    return angle;
}
