#include "PlayerCameraUpdate.hpp"
#include <math.h>

// Float math helpers of the camera. Each keeps its intermediate in a double,
// as TH12's exact secondary-actor geometry does, and so realigns its own frame.

float __stdcall PlayerCameraAbsolute(float value)
{
    double magnitude = value;
    magnitude = fabs(magnitude);
    return static_cast<float>(magnitude);
}

float __stdcall PlayerCameraAngleToPlayer(const CameraVector *position)
{
    const CameraVector &player = g_PlayerSystem->position;
    float dx = position->x - player.x;
    float dy = position->y - player.y;
    if (dy == 0.0f && dx == 0.0f) return 1.5707964f;
    double angle = atan2(static_cast<double>(dy), static_cast<double>(dx));
    return static_cast<float>(angle);
}

float __stdcall PlayerCameraVectorAngle(const CameraVector *vector)
{
    double angle = atan2(static_cast<double>(vector->y), static_cast<double>(vector->x));
    return static_cast<float>(angle);
}

float __stdcall PlayerCameraDistance(const CameraVector *position, const CameraVector *reference)
{
    double dy = static_cast<double>(position->y) - reference->y;
    double dx = static_cast<double>(position->x) - reference->x;
    float squared = static_cast<float>(dx * dx + dy * dy);
    return static_cast<float>(sqrt(static_cast<double>(squared)));
}

float __stdcall PlayerCameraAngleTowardPlayer(const CameraVector *position)
{
    const CameraVector &player = g_PlayerSystem->position;
    float dx = player.x - position->x;
    float dy = player.y - position->y;
    if (dy == 0.0f && dx == 0.0f) return 1.5707964f;
    double angle = atan2(static_cast<double>(dy), static_cast<double>(dx));
    return static_cast<float>(angle);
}

// TH12's exact SecondaryScriptAngleDifference: the signed turn, wrapped by 2pi.
float __stdcall PlayerCameraShotAngleDifference(float angle, float reference)
{
    if (angle - reference > static_cast<double>(3.1415927f))
        return static_cast<float>(angle - (reference + static_cast<double>(6.2831855f)));
    if (reference - angle > static_cast<double>(3.1415927f))
        return static_cast<float>(angle - (reference - static_cast<double>(6.2831855f)));
    return angle - reference;
}
