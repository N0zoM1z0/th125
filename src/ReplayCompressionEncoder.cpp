#include "ReplayCompression.hpp"
#include <stdlib.h>

unsigned char *__stdcall CompressReplayData(const void *data, int size, int *compressedSize)
{
    const unsigned char *input = static_cast<const unsigned char *>(data);
    unsigned char mask;
    unsigned int bits;
    unsigned char *output;
    int matchLength;
    unsigned char *out;
    unsigned int position;
    int count;
    int length;
    const unsigned char *cursor;
    int matchPosition;
    int bytesToCopy;
    int c;
    unsigned int bit;

    mask = 0x80;
    bits = 0;
    output = static_cast<unsigned char *>(malloc(size * 2));
    if (!output) return 0;
    cursor = input;
    out = output;
    *compressedSize = 0;
    ResetReplayCompressionTree();
    position = 1;
    for (count = 0; count < 18; ++count)
    {
        c = cursor - input < size ? *cursor++ : -1;
        if (c == -1) break;
        g_ReplayCompressionWindow[position + count] = static_cast<unsigned char>(c);
    }
    length = count;
    g_ReplayCompressionRoot = 1;
    g_ReplayCompressionNodes[1].parent = 0x2000;
    g_ReplayCompressionNodes[1].right = 0;
    g_ReplayCompressionNodes[1].left = 0;
    matchLength = 0;
    matchPosition = 0;

    while (length > 0)
    {
        if (matchLength > length) matchLength = length;
        if (matchLength <= 2)
        {
            bytesToCopy = 1;
            bits |= mask;
            if (!(mask >>= 1)) { *out++ = static_cast<unsigned char>(bits); bits = 0; mask = 0x80; }
            for (bit = 0x80; bit; bit >>= 1)
            {
                if (g_ReplayCompressionWindow[position] & bit) bits |= mask;
                if (!(mask >>= 1)) { *out++ = static_cast<unsigned char>(bits); bits = 0; mask = 0x80; }
            }
        }
        else
        {
            if (!(mask >>= 1)) { *out++ = static_cast<unsigned char>(bits); bits = 0; mask = 0x80; }
            for (bit = 0x1000; bit; bit >>= 1)
            {
                if (matchPosition & bit) bits |= mask;
                if (!(mask >>= 1)) { *out++ = static_cast<unsigned char>(bits); bits = 0; mask = 0x80; }
            }
            for (bit = 8; bit; bit >>= 1)
            {
                if ((matchLength - 3) & bit) bits |= mask;
                if (!(mask >>= 1)) { *out++ = static_cast<unsigned char>(bits); bits = 0; mask = 0x80; }
            }
            bytesToCopy = matchLength;
        }
        for (count = 0; count < bytesToCopy; ++count)
        {
            int end = (position + 18) & 0x1fff;
            if (g_ReplayCompressionNodes[end].parent)
            {
                int replacement;
                if (!g_ReplayCompressionNodes[end].right)
                    replacement = g_ReplayCompressionNodes[end].left;
                else if (!g_ReplayCompressionNodes[end].left)
                    replacement = g_ReplayCompressionNodes[end].right;
                else
                {
                    replacement = g_ReplayCompressionNodes[end].left;
                    while (g_ReplayCompressionNodes[replacement].right)
                        replacement = g_ReplayCompressionNodes[replacement].right;
                    DeleteReplayCompressionNode(replacement);
                    ReplaceReplayCompressionNode(end, replacement);
                    goto removed;
                }
                g_ReplayCompressionNodes[replacement].parent = g_ReplayCompressionNodes[end].parent;
                if (g_ReplayCompressionNodes[g_ReplayCompressionNodes[end].parent].right == end)
                    g_ReplayCompressionNodes[g_ReplayCompressionNodes[end].parent].right = replacement;
                else
                    g_ReplayCompressionNodes[g_ReplayCompressionNodes[end].parent].left = replacement;
                g_ReplayCompressionNodes[end].parent = 0;
            }
removed:
            c = cursor - input < size ? *cursor++ : -1;
            if (c == -1)
                --length;
            else
                g_ReplayCompressionWindow[end] = static_cast<unsigned char>(c);
            position = (position + 1) & 0x1fff;
            if (length)
                matchLength = FindReplayCompressionMatch(position, &matchPosition);
        }
    }
    if (!(mask >>= 1)) { *out++ = static_cast<unsigned char>(bits); bits = 0; mask = 0x80; }
    for (bit = 0x1000; bit; bit >>= 1)
        if (!(mask >>= 1)) { *out++ = static_cast<unsigned char>(bits); bits = 0; mask = 0x80; }
    *compressedSize = static_cast<int>(out - output);
    return output;
}
