#include "BulletMotionExtra.hpp"
extern "C" int __stdcall BulletMotionExtraProbe(BulletTransformView *bullet)
{
    int result = StepBulletBounce(bullet);
    result += StepBulletWrap0(bullet);
    result += StepBulletWrap1(bullet);
    result += StepBulletPositionTween(bullet);
    result += StepBulletAngleSpeed(bullet);
    result += StepBulletSpecial(bullet);
    result += ReflectBulletLeft(bullet);
    result += ReflectBulletRight(bullet);
    result += ReflectBulletTop(bullet);
    result += ReflectBulletBottom(bullet);
    return result;
}
