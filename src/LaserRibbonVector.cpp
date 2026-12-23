#include "LaserRibbonVector.hpp"

void LaserRibbonVectorView::FromAngleMagnitude(float angle, float magnitude)
{
    // One FSINCOS and two products, without rounding the trigonometric
    // results to float before scaling. Z belongs to the caller.
    __asm {
        mov eax, this
        fld angle
        fsincos
        fmul magnitude
        fstp [eax]CameraVectorData.x
        fmul magnitude
        fstp [eax]CameraVectorData.y
    }
}
