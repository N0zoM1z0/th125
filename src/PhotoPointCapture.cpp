#include "PhotoPointCapture.hpp"
#include <math.h>

int __stdcall CheckRotatedCapturePoint(float x, float y, float width, float height,
    float angle, float pointX, float pointY)
{
    float dx = pointX - x;
    float dy = pointY - y;
    float sine = sinf(-angle);
    float cosine = cosf(-angle);
    if (fabsf(dx * cosine - dy * sine) <= width * 0.5 &&
        fabsf(dx * sine + dy * cosine) <= height * 0.5)
        return 1;
    return 0;
}
