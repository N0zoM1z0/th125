#include "CameraVector.hpp"
#include <math.h>

// True when a circle of the given radius lies wholly inside the rotated photo
// frame: the point is taken into the frame's axes (rotation by -angle) and
// each axis is checked against half the frame less the radius.
int __stdcall PlayerCameraFrameContainsCircle(float x, float y, float width, float height,
    float angle, float pointX, float pointY, float radius)
{
    CameraVector relative;
    relative.x = pointX - x;
    relative.y = pointY - y;
    float rotation = -angle;
    float sine = sinf(rotation);
    float cosine = cosf(rotation);
    float rx = cosine * relative.x - sine * relative.y;
    if (fabsf(rx) <= width * 0.5 - radius)
    {
        float ry = sine * relative.x + cosine * relative.y;
        if (fabsf(ry) <= height * 0.5 - radius)
            return 1;
    }
    return 0;
}

// True when a target, widened by the margins, has left the 384x448 field.
int __stdcall PlayerCameraTargetOutsideField(const CameraVector *position,
    float horizontalMargin, float verticalMargin)
{
    if (position->x + horizontalMargin <= -192.0 || position->x - horizontalMargin >= 192.0 ||
        position->y + verticalMargin <= 0.0 || position->y - verticalMargin >= 448.0)
        return 1;
    return 0;
}
