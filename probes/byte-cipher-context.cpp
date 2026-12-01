#include "ByteCipher.hpp"

// Dynamic compile-only calls preserve every real transform argument. This
// caller is not a replacement for a native replay/statistics writer.
extern "C" unsigned char *__stdcall ByteCipherProbe(int gather, unsigned char *data,
    int size, unsigned char key, unsigned char step, int blockSize, int limit)
{
    if (gather)
        return GatherXorBlocks(data, size, key, step, blockSize, limit);
    return ScatterXorBlocks(data, size, key, step, blockSize, limit);
}
