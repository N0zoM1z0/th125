#include "PhotoIntersection.hpp"
#include "LineEquation.hpp"
#include "PhotoGeometry.hpp"
#include <math.h>

int __stdcall IntersectPhotoSegments(float ax, float ay, float bx, float by,
    float cx, float cy, float dx, float dy, float *x, float *y)
{
    if (PhotoSegmentsIntersect(ax, ay, bx, by, cx, cy, dx, dy))
    {
        struct Equation { float slope, intercept; };
        Equation first, second;
        int verticalA = GetLineEquation(&first.intercept, &first.slope, ax, ay, bx, by);
        int verticalB = GetLineEquation(&second.intercept, &second.slope, cx, cy, dx, dy);

        if (verticalA)
        {
            if (!verticalB)
            {
                *x = ax;
                *y = ax * second.slope + second.intercept;
                return 1;
            }
            if (fabsf(ax - cx) < 0.001f)
            {
                *x = ax;
                *y = ay;
                return 1;
            }
        }
        else
        {
            if (verticalB)
            {
                *x = cx;
                *y = cx * first.slope + first.intercept;
                return 1;
            }
            // Compute Y from the wide ratio, not from the already rounded X.
            double offset = static_cast<double>(second.intercept) - first.intercept;
            double gradient = static_cast<double>(first.slope) - second.slope;
            *x = static_cast<float>(offset / gradient);
            *y = static_cast<float>(first.intercept + first.slope * offset / gradient);
            return 1;
        }
    }
    return 0;
}
