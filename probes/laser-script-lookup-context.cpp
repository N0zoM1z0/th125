#include "LaserScriptLookup.hpp"

extern "C" LaserDataCaptureView *__stdcall LaserScriptLookupProbe(LaserDataCaptureView *start, unsigned int id)
{
    return FindScriptLaser(start, id);
}
