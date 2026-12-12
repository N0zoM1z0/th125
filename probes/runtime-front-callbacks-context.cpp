#include "RuntimeFront.hpp"

extern "C" int __stdcall RuntimeFrontCallbacksProbe(RuntimeFrontView *front, int draw)
{
    if (draw) return RuntimeFrontDrawCallback(front);
    return RuntimeFrontTickCallback(front);
}
