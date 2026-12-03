#include "BulletUpdate.hpp"
#include "Random.hpp"

float NextBulletRandomAngle()
{
    const float unit = static_cast<float>(
        static_cast<float>(NextRandom32(&g_TextRandomState)) / 2147483648.0 - 1.0);
    return static_cast<float>(unit * static_cast<double>(3.1415927f));
}

void BulletVectorView::FromAngleMagnitude(float angle, float magnitude)
{
    // Scale both x87 results before narrowing; the caller owns Z.
    __asm {
        mov eax, this
        fld angle
        fsincos
        fmul magnitude
        fstp [eax]BulletVectorView.x
        fmul magnitude
        fstp [eax]BulletVectorView.y
    }
}
