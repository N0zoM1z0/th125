#pragma once

inline unsigned int __stdcall SumAlignedWords(int bytes, const void *data)
{
    const unsigned int *cursor = static_cast<const unsigned int *>(data);
    unsigned int sum = 0;
    bytes -= bytes & 3;
    while (bytes > 0)
    {
        sum += *cursor;
        bytes -= 4;
        ++cursor;
    }
    return sum;
}
