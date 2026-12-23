#include "AngleMath.hpp"

// TH125 stores double representations of float-rounded pi and two pi. External
// linkage gives linked comparisons a symbol for each constant.
extern "C" const double kPi = static_cast<double>(3.14159265358979323846f);
extern "C" const double kTwoPi = static_cast<double>(6.28318530717958647692f);

float __stdcall NormalizeAngle(float angle)
{
    int corrections = 0;
    while (angle > kPi)
    {
        angle = static_cast<float>(angle - kTwoPi);
        if (corrections++ > 32)
            break;
    }
    while (angle < -kPi)
    {
        angle = static_cast<float>(angle + kTwoPi);
        if (corrections++ > 32)
            break;
    }
    return angle;
}

float __stdcall AddAngles(float angle, float offset)
{
    angle += offset;
    int corrections = 0;
    while (angle > kPi)
    {
        angle = static_cast<float>(angle - kTwoPi);
        if (corrections++ > 32)
            break;
    }
    while (angle < -kPi)
    {
        angle = static_cast<float>(angle + kTwoPi);
        if (corrections++ > 32)
            break;
    }
    return angle;
}

// The signed shortest turn from reference to angle, for both in [-pi, pi].
float __stdcall SecondaryAngleDifference(float angle, float reference)
{
    if (angle - reference > kPi)
        return static_cast<float>(angle - (reference + kTwoPi));
    if (reference - angle > kPi)
        return static_cast<float>(angle - (reference - kTwoPi));
    return angle - reference;
}
