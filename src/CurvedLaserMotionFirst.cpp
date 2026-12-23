#include "CurvedLaserMotion.hpp"
#include "AngleMath.hpp"
#include <math.h>
#pragma intrinsic(sqrt, atan2)

void __stdcall WriteLaserRibbonPolar(CameraVector *position, float angle, float magnitude);

namespace
{
static __forceinline CameraVector ScaleMotion(const CameraVector &direction, float factor)
{
    CameraVector scaled;
    scaled.x = direction.x * factor;
    scaled.y = direction.y * factor;
    scaled.z = factor * direction.z;
    return scaled;
}

static __forceinline void SetMotionPosition(CurvedLaserPointMotionView *point,
    const CameraVector &origin, const CameraVector &offset)
{
    LaserCapturePosition position;
    position.x = offset.x + origin.x;
    position.y = origin.y + offset.y;
    position.z = origin.z + offset.z;
    point->position = position;
}
}

void __stdcall EvaluateCurvedLaserFirstPoint(CurvedLaserActionRecord *action,
    CurvedLaserPointMotionView *point, float *speed, float *angle, float frame)
{
    float elapsed = frame - action->startFrame;
    switch (action->flags)
    {
    case 0:
        {
            CameraVector offset = ScaleMotion(action->direction, elapsed);
            offset = ScaleMotion(offset, action->speed);
            SetMotionPosition(point, action->origin, offset);
            *speed = action->speed;
            *angle = action->angle;
        }
        break;

    case 1:
        if (action->unknown038 < -990.0)
        {
            float doubled = elapsed * action->unknown034 + (action->speed + action->speed);
            CameraVector offset = ScaleMotion(action->direction, doubled);
            float steps = static_cast<float>(1.0 + elapsed);
            offset = ScaleMotion(offset, steps);
            offset.x = static_cast<float>(offset.x * 0.5);
            offset.y = static_cast<float>(offset.y * 0.5);
            offset.z = static_cast<float>(offset.z * 0.5);
            SetMotionPosition(point, action->origin, offset);
            *speed = elapsed * action->unknown034 + action->speed;
            *angle = action->angle;
        }
        else
        {
            CameraVector origin = action->origin;
            CameraVector velocity, acceleration;
            velocity.z = 0.0f;
            acceleration.z = 0.0f;
            WriteLaserRibbonPolar(&velocity, action->angle, action->speed);
            WriteLaserRibbonPolar(&acceleration, action->unknown038, action->unknown034);
            velocity.x = acceleration.x + velocity.x;
            velocity.y = acceleration.y + velocity.y;
            velocity.z = acceleration.z + velocity.z;
            CameraVector offset = ScaleMotion(velocity, elapsed);
            SetMotionPosition(point, origin, offset);
            *speed = sqrtf(velocity.x * velocity.x + velocity.y * velocity.y);
            *angle = atan2f(velocity.y, velocity.x);
        }
        break;

    case 2:
        {
            CameraVector origin = action->origin;
            float currentAngle = action->angle;
            float currentSpeed = action->speed;
            CameraVector direction;
            direction.z = 0.0f;
            for (int steps = static_cast<int>(elapsed); steps > 0; --steps)
            {
                WriteLaserRibbonPolar(&direction, currentAngle, currentSpeed);
                currentAngle = NormalizeAngle(currentAngle + action->unknown038);
                currentSpeed += action->unknown034;
                origin.x = direction.x + origin.x;
                origin.y = direction.y + origin.y;
                origin.z += direction.z;
            }
            WriteLaserRibbonPolar(&direction, currentAngle, currentSpeed);
            float wholeFrame = static_cast<float>(floor(static_cast<double>(elapsed)));
            float fraction = elapsed - wholeFrame;
            CameraVector offset = ScaleMotion(direction, fraction);
            SetMotionPosition(point, origin, offset);
            *speed = currentSpeed;
            *angle = currentAngle;
        }
        break;
    }
}
