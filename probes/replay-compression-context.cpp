#include "ReplayCompression.hpp"
extern "C" unsigned char *__stdcall ReplayCompressionProbe(
    const void *input, int size, int *packedSize)
{
    return CompressReplayData(input, size, packedSize);
}
