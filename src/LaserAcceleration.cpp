#include "LaserAcceleration.hpp"
#include "StageTween.hpp"
#include <math.h>

namespace
{
struct AccelerationVector : CameraVector
{
    AccelerationVector &operator+=(const CameraVector &other)
    {
        x = x + other.x;
        y = y + other.y;
        z = other.z + z;
        return *this;
    }
};
__forceinline int AccelerateLaser(LaserAccelerationState *laser)
{
    if (laser->accelerationTime.current >= laser->duration)
    {
        laser->activeActions &= ~4u;
        return 1;
    }
    laser->speed += laser->speedDelta * g_AnimationTimeScale;
    CameraVector delta;
    delta.x = laser->acceleration.x * g_AnimationTimeScale;
    delta.y = laser->acceleration.y * g_AnimationTimeScale;
    delta.z = laser->acceleration.z * g_AnimationTimeScale;
    reinterpret_cast<AccelerationVector &>(laser->velocity) += delta;
    if (fabsf(laser->velocity.x) > static_cast<double>(0.0001f) ||
        fabsf(laser->velocity.y) > static_cast<double>(0.0001f))
        laser->heading = atan2f(laser->velocity.y, laser->velocity.x);
    AdvanceStageTimer(&laser->accelerationTime);
    return 0;
}
}

int LineLaserAccelerationView::Accelerate()
{
    return AccelerateLaser(this);
}

int CurvedLaserAccelerationView::Accelerate()
{
    return AccelerateLaser(this);
}
