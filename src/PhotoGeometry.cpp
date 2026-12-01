#include "PhotoGeometry.hpp"

// TH125 0x00464820..0x00464915. Project from the shared corner B along BA/BC.
int __stdcall PhotoPointInRectangle(float ax, float ay, float bx, float by,
                                   float cx, float cy, float px, float py)
{
    float ux = ax - bx;
    float uy = ay - by;
    float vx = cx - bx;
    float vy = cy - by;
    float wx = px - bx;
    float wy = py - by;
    float first = (ux * wx + uy * wy) / (ux * ux + uy * uy);
    float second = (vx * wx + vy * wy) / (vy * vy + vx * vx);
    if (first >= 0.0f && first <= 1.0f && second >= 0.0f && second <= 1.0f)
        return 1;
    return 0;
}

// TH125 0x00464C30..0x00464E28. Preserve the target's collinear branch order.
int __stdcall PhotoSegmentsIntersect(float ax, float ay, float bx, float by,
                                    float cx, float cy, float dx, float dy)
{
    float first = (cy - ay) * (ax - bx) + (ax - cx) * (ay - by);
    float second = (ax - dx) * (ay - by) + (dy - ay) * (ax - bx);
    if (first * second > 0.0f)
        return 0;

    if (first == 0.0f && second == 0.0f)
    {
        // The orientation value is dead here and becomes endpoint-swap scratch.
        if (bx < ax)
        {
            first = bx; bx = ax; ax = first;
            first = by; by = ay; ay = first;
        }
        if (dx < cx)
        {
            first = dx; dx = cx; cx = first;
            first = dy; dy = cy; cy = first;
        }
        return dx >= ax && dy >= ay && bx >= cx && by >= cy;
    }

    first = (by - cy) * (cx - dx) + (cx - bx) * (cy - dy);
    second = (cx - ax) * (cy - dy) + (ay - cy) * (cx - dx);
    if (first * second > 0.0f)
        return 0;
    return 1;
}
