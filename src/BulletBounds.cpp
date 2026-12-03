#include "BulletUpdate.hpp"
#include "BulletMotionExtra.hpp"

namespace
{
template<int Top>
static __forceinline int OutsideUsingHalfSize(const BulletVectorView *position, float width, float height)
{
    const double halfWidth = width * 0.5;
    // Negate the outside tests so unordered coordinates keep the native behavior.
    if (!(position->x + halfWidth <= -192.0) && !(position->x - halfWidth >= 192.0))
    {
        const double halfHeight = 0.5 * height;
        if (!(position->y + halfHeight <= static_cast<double>(Top)) && !(position->y - halfHeight >= 448.0)) return 0;
    }
    return 1;
}
}

int __stdcall IsBulletOutside(const BulletVectorView *position, float width, float height)
{
    return OutsideUsingHalfSize<-64>(position, width, height);
}

int __stdcall IsBulletFullyOutside(const BulletVectorView *position, float width, float height)
{
    return OutsideUsingHalfSize<0>(position, width, height);
}

int __stdcall IsBulletOutsideMargin(const BulletVectorView *position, float x, float y)
{
    if (!(position->x + x <= -192.0) && !(position->x - x >= 192.0))
    {
        if (!(y + position->y <= 0.0) && !(position->y - y >= 448.0)) return 0;
    }
    return 1;
}
