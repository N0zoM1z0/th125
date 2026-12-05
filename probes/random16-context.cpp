// Non-runnable caller context. Inputs remain independent and unknown.
#include "../src/Random.hpp"

unsigned short __stdcall NextRandom16(TextRandomStateView *state);

extern "C" unsigned int __stdcall Random16Probe(TextRandomStateView *a, TextRandomStateView *b)
{
    unsigned int first = NextRandom16(a);
    return first ^ NextRandom16(b);
}
