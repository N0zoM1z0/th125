// Ordinary diagnostic calls retain all seven complete motion owners.
#include "BulletUpdate.hpp"
extern "C" int __stdcall BulletMotionProbe(BulletTransformView *bullet)
{
    int result = StepBulletDeceleration(bullet);
    result += StepBulletVectorAcceleration(bullet);
    result += StepBulletSpeedChange(bullet);
    result += StepBulletPolarAcceleration(bullet);
    result += StepBulletRelativeDirection(bullet);
    result += StepBulletAbsoluteDirection(bullet);
    result += StepBulletAimedDirection(bullet);
    return result;
}
