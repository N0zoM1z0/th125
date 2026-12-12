#include "StraightLaserContact.hpp"
#include <math.h>

namespace
{
struct LaserContactVector : CameraVector
{
    LaserContactVector(float xValue, float yValue, float zValue)
    { x = xValue; y = yValue; z = zValue; }

    __forceinline LaserContactVector operator+(const LaserContactVector &other) const
    { return LaserContactVector(x + other.x, y + other.y, z + other.z); }
    __forceinline LaserContactVector operator-(const LaserContactVector &other) const
    { return LaserContactVector(x - other.x, y - other.y, z - other.z); }
};

__forceinline LaserContactVector RotateLaserContact(float cosine, float sine,
    const LaserContactVector &v)
{
    return LaserContactVector(cosine * v.x - sine * v.y,
        sine * v.x + cosine * v.y, v.z);
}

struct LaserContactMotion
{
    unsigned char unknown000[0x50];
    CameraVector origin, velocity;
    float angle, length, width;
};

typedef char LaserContactLayout[(offsetof(LaserContactMotion, angle) == 0x68 &&
    offsetof(LaserContactMotion, length) == 0x6c &&
    offsetof(LaserContactMotion, width) == 0x70) ? 1 : -1];

__forceinline int TestLaserContact(const LaserContactMotion &motion,
    const CameraVector *center, float radius)
{
    LaserContactVector relative(center->x - motion.origin.x, center->y - motion.origin.y,
        center->z - motion.origin.z);
    double negativeAngle = -motion.angle;
    float sine = sinf(static_cast<float>(negativeAngle));
    float cosine = cosf(static_cast<float>(negativeAngle));
    relative = RotateLaserContact(cosine, sine, relative);
    LaserContactVector margin(radius, radius, radius);
    LaserContactVector lower = relative - margin;
    LaserContactVector upper = relative + margin;
    if (lower.x > motion.length) return 0;
    if (lower.y > motion.width * 0.5 || upper.x < 0.0f ||
        upper.y < -motion.width * 0.5)
        return 0;
    return 2;
}
}

int LineLaserContactView::Contact(const CameraVector *center, float radius)
{
    return TestLaserContact(*reinterpret_cast<const LaserContactMotion *>(this), center, radius);
}

int InfiniteLaserContactView::Contact(const CameraVector *center, float radius)
{
    return TestLaserContact(*reinterpret_cast<const LaserContactMotion *>(this), center, radius);
}
