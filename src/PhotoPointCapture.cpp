#include "PhotoPointCapture.hpp"
#include "CameraVector.hpp"
#include "BulletCancel.hpp"
#include <math.h>

int __stdcall CheckRotatedCapturePoint(float cx, float cy, float w, float h, float angle, float px, float py) {
    CameraVector d;
    d.x = px - cx;
    d.y = py - cy;
    float negAngle = -angle;
    float s = sinf(negAngle);
    float c = cosf(negAngle);
    float rx = c * d.x - s * d.y;
    if (fabsf(rx) <= w * 0.5) {
        float ry = s * d.x + c * d.y;
        if (fabsf(ry) <= h * 0.5) {
            return 1;
        }
    }
    return 0;
}

int __stdcall CheckRotatedCaptureCircle(float cx, float cy, float w, float h, float angle, float px, float py, float r) {
    CameraVector d;
    d.x = px - cx;
    d.y = py - cy;
    float negAngle = -angle;
    float s = sinf(negAngle);
    float c = cosf(negAngle);
    float rx = c * d.x - s * d.y;
    d.y = s * d.x + c * d.y;
    const float &ry = d.y;
    if (fabsf(rx) <= w * 0.5 + r && fabsf(ry) <= h * 0.5)
        return 1;
    if (fabsf(rx) <= w * 0.5 && fabsf(ry) <= h * 0.5 + r)
        return 1;

    // The rectangle center arguments are dead after transformation.
    // Reuse them for the four rounded corner-relative positions.
    cx = static_cast<float>(rx - w * 0.5);
    cy = static_cast<float>(ry - h * 0.5);
    if (cx * cx + cy * cy < r * r)
        return 1;
    cx = static_cast<float>(rx + w * 0.5);
    cy = static_cast<float>(ry - h * 0.5);
    if (cx * cx + cy * cy < r * r)
        return 1;
    cx = static_cast<float>(rx - w * 0.5);
    cy = static_cast<float>(ry + h * 0.5);
    if (cx * cx + cy * cy < r * r)
        return 1;
    cx = static_cast<float>(rx + w * 0.5);
    cy = static_cast<float>(ry + h * 0.5);
    if (cx * cx + cy * cy < r * r)
        return 1;
    return 0;
}
