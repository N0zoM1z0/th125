#include "PhotoPointCapture.hpp"
#include "BulletCancel.hpp"

extern "C" int __stdcall PhotoGeometryCaptureProbe(float x, float y, float w,
    float h, float angle, float px, float py, float radius, int mode)
{
    if (mode == 0) return CheckRotatedCapturePoint(x, y, w, h, angle, px, py);
    if (mode == 1) return CheckRotatedCaptureCircle(x, y, w, h, angle, px, py, radius);
    return CheckRotatedCapturePoint(y, x, h, w, -angle, py, px) +
        CheckRotatedCaptureCircle(y, x, h, w, -angle, py, px, radius);
}
