#include "ReplayCompression.hpp"
#include <string.h>

void __cdecl ResetReplayCompressionTree()
{
    memset(g_ReplayCompressionWindow, 0, sizeof(g_ReplayCompressionWindow));
    int *field = &g_ReplayCompressionNodes[0].left;
    do
    {
        field[-1] = 0;
        field[0] = 0;
        field[1] = 0;
        field += 3;
    } while (reinterpret_cast<int>(field) < reinterpret_cast<int>(g_ReplayCompressionWindow));
}
