#include "BulletTransform.hpp"

void BulletScalarTween::ResetTime()
{
    if (!(time.flags & 1))
    {
        time.fraction = 0.0f;
        time.current = 0;
        time.previous = -999999;
        time.scale = &g_AnimationTimeScale;
        time.flags |= 1;
    }
    time.fraction = 0.0f;
    time.current = 0;
    time.previous = -1;
}
