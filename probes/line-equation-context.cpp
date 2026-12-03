#include "LineEquation.hpp"

typedef int (__fastcall *LineEquation)(float *, float *, float, float, float, float);
LineEquation volatile g_LineEquationProbe = &GetLineEquation;

extern "C" int __stdcall LineEquationProbe(float *intercept, float *slope,
    float ax, float ay, float bx, float by)
{
    return g_LineEquationProbe(intercept, slope, ax, ay, bx, by);
}
