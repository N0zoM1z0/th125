#include "ByteCipher.hpp"
#include <stdlib.h>
#include <string.h>

// TH10 cursor form, independently reviewed over both complete TH12 owners.
unsigned char *__stdcall ScatterXorBlocks(unsigned char *data, int size, unsigned char key,
                       unsigned char step, int blockSize,
                       int limit)
{
    int remainder = size % blockSize;
    int unencryptedBytes = remainder < blockSize / 4 ? remainder : 0;
    int copySize = limit > size ? size : limit;
    unsigned char *output = data;
    unsigned char *temporary = static_cast<unsigned char *>(malloc(copySize));
    unsigned char *input = temporary;
    if (temporary == NULL)
        return data;

    size -= (size & 1) + unencryptedBytes;
    memcpy(temporary, data, copySize);
    while (size > 0 && limit > 0)
    {
        if (size < blockSize)
            blockSize = size;
        unsigned char *end = output + blockSize;
        int i;
        // Cipher bytes arrive in order; the plain bytes fill the chunk from
        // its back, every other byte per pass.
        output = end - 1;
        for (i = (blockSize + 1) / 2; i > 0; i--)
        {
            *output = *input ^ key;
            output -= 2;
            key += step;
            input++;
        }
        output = end - 2;
        for (i = blockSize / 2; i > 0; i--)
        {
            *output = *input ^ key;
            output -= 2;
            key += step;
            input++;
        }
        size -= blockSize;
        limit -= blockSize;
        output = end;
    }

    free(temporary);
    return data;
}

unsigned char *__stdcall GatherXorBlocks(unsigned char *data, int size, unsigned char key,
                       unsigned char step, int blockSize,
                       int limit)
{
    int remainder = size % blockSize;
    int unencryptedBytes = remainder < blockSize / 4 ? remainder : 0;
    int copySize = limit > size ? size : limit;
    unsigned char *output = data;
    unsigned char *temporary = static_cast<unsigned char *>(malloc(copySize));
    unsigned char *input = temporary;
    if (temporary == NULL)
        return data;

    size -= (size & 1) + unencryptedBytes;
    memcpy(temporary, data, copySize);
    while (size > 0 && limit > 0)
    {
        if (size < blockSize)
            blockSize = size;
        unsigned char *end = input + blockSize;
        int i;
        // The mirror of ScatterXorBlocks: plain bytes are read from the back of the
        // chunk and the cipher bytes are written in order.
        input = end - 1;
        for (i = (blockSize + 1) / 2; i > 0; i--)
        {
            *output = *input ^ key;
            input -= 2;
            key += step;
            output++;
        }
        input = end - 2;
        for (i = blockSize / 2; i > 0; i--)
        {
            *output = *input ^ key;
            input -= 2;
            key += step;
            output++;
        }
        size -= blockSize;
        limit -= blockSize;
        input = end;
    }

    free(temporary);
    return data;
}
