#include "LineEquation.hpp"
#include <math.h>

int __fastcall GetLineEquation(float *intercept, float *slope,
    float ax, float ay, float bx, float by)
{
    // Only the near-vertical test narrows the difference to float.
    double dx = static_cast<double>(bx) - ax;
    if (fabsf(static_cast<float>(dx)) < 0.01f)
    {
        *slope = 0.0f;
        *intercept = ax;
        return 1;
    }

    double dy = static_cast<double>(by) - ay;
    *slope = dy / dx;
    *intercept = ay - ax * dy / dx;
    return 0;
}
