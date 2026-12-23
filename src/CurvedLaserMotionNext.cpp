#include "CurvedLaserMotion.hpp"
#include "AngleMath.hpp"
#include <math.h>
#pragma intrinsic(sqrt, atan2)

void __stdcall WriteLaserRibbonPolar(CameraVector *position, float angle, float magnitude);

namespace
{
static __forceinline CameraVector ScaleDirection(const CameraVector &direction, float speed)
{
    CameraVector offset;
    offset.x = speed * direction.x;
    offset.y = direction.y * speed;
    offset.z = speed * direction.z;
    return offset;
}
static __forceinline LaserCapturePosition RetractPoint(const LaserCapturePosition &point,
    const CameraVector &direction, float speed)
{
    CameraVector offset = ScaleDirection(direction, speed);
    LaserCapturePosition result;
    result.x = point.x - offset.x;
    result.y = point.y - offset.y;
    result.z = point.z - offset.z;
    return result;
}
}

void __stdcall EvaluateCurvedLaserNextPoint(CurvedLaserActionRecord *action,
    CurvedLaserPointMotionView *point, const CurvedLaserPointMotionView *previous,
    float *speed, float *angle, float previousSpeed, float previousAngle, float frame)
{
    switch (action->flags)
    {
    case 0:
        point->position = RetractPoint(previous->position, action->direction, action->speed);
        *speed = action->speed;
        *angle = action->angle;
        break;

    case 1:
        if (action->unknown038 < -990.0)
        {
            float currentSpeed = previousSpeed - action->unknown034;
            point->position = RetractPoint(previous->position, action->direction, currentSpeed);
            *speed = action->speed - action->unknown034;
            *angle = previousAngle;
        }
        else
        {
            CameraVector offset, acceleration;
            offset.z = 0.0f;
            acceleration.z = 0.0f;
            WriteLaserRibbonPolar(&offset, previousAngle, -previousSpeed);
            WriteLaserRibbonPolar(&acceleration, action->unknown038, -action->unknown034);
            offset.x = acceleration.x + offset.x;
            offset.y = acceleration.y + offset.y;
            offset.z = acceleration.z + offset.z;
            LaserCapturePosition position;
            position.x = previous->position.x + offset.x;
            position.y = previous->position.y + offset.y;
            position.z = previous->position.z + offset.z;
            point->position = position;
            *speed = sqrtf(offset.x * offset.x + offset.y * offset.y);
            *angle = atan2f(offset.y, offset.x);
        }
        break;

    case 2:
        {
            CameraVector direction;
            direction.z = 0.0f;
            WriteLaserRibbonPolar(&direction, previousAngle, previousSpeed);
            float wholeFrame = static_cast<float>(floor(static_cast<double>(frame)));
            float leadingFraction = frame - wholeFrame;
            point->position = RetractPoint(previous->position, direction, leadingFraction);

            *speed = previousSpeed - action->unknown034;
            *angle = NormalizeAngle(previousAngle - action->unknown038);
            WriteLaserRibbonPolar(&direction, *angle, *speed);
            float trailingFraction = static_cast<float>(1.0 - frame + wholeFrame);
            point->position = RetractPoint(point->position, direction, trailingFraction);
        }
        break;
    }
}
