#include "CameraVector.hpp"
#include <math.h>

// Native realigns its frame to eight bytes; that remains open (see notes).
// True when a circle of the given radius lies wholly inside the rotated photo
// frame: the point is taken into the frame's axes (rotation by -angle) and
// each axis is checked against half the frame less the radius.
int __stdcall PlayerCameraFrameContainsCircle(float x, float y, float width, float height,
    float angle, float pointX, float pointY, float radius)
{
    float dx = pointX - x;
    float dy = pointY - y;
    float rotation = -angle;
    float cosine = cosf(rotation);
    float sine = sinf(rotation);
    if (fabsf(dx * sine - dy * cosine) <= width * 0.5 - radius &&
        fabsf(dx * cosine + dy * sine) <= height * 0.5 - radius)
        return 1;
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
