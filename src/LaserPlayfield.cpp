#include "LaserPlayfield.hpp"

int LaserCapturePosition::OutsidePlayfield(float marginX, float marginY) const
{
    if (x + marginX <= -192.0 || x - marginX >= 192.0 ||
        y + marginY <= 0.0 || y - marginY >= 448.0)
        return 1;
    return 0;
}
