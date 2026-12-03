#include "LaserPlayfield.hpp"

extern "C" int __stdcall LaserPlayfieldProbe(const LaserCapturePosition *p, float x, float y)
{
    return p->OutsidePlayfield(x, y);
}
