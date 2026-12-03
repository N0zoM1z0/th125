#include "PhotoPointCapture.hpp"

extern "C" int __stdcall PhotoPointCaptureProbe(float x, float y, float width,
    float height, float angle, float pointX, float pointY)
{
    return CheckRotatedCapturePoint(x, y, width, height, angle, pointX, pointY);
}
