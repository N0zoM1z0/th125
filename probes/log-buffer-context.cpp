#include "LogBuffer.hpp"

extern "C" const char *__stdcall LogBufferProbe(LogBufferView *log,
    const char *format, int value)
{
    return AppendLog(log, format, value);
}
