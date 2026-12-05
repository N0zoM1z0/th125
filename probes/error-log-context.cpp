#include "../src/ErrorLog.hpp"
extern "C" const char *__stdcall ErrorLogProbe(ErrorLogBufferView *a, ErrorLogBufferView *b,
                                                const char *format, unsigned int value)
{
    AppendErrorLog(a, format, value);
    return AppendErrorLog(b, format, value);
}
