#include "SceneCompletionTiming.hpp"
#include <stdlib.h>

namespace
{
__forceinline void DivideRecord(div_t &result, int value, const int &divisor)
{
    result.quot = value / divisor;
    result.rem = value % divisor;
}
}

int __stdcall CheckSceneCompletionCode(const SceneCompletionTimingView *self)
{
    const int code = self->recordCode;
    div_t hundreds, upper, high, low;
    DivideRecord(hundreds, code, 100);
    DivideRecord(upper, hundreds.quot, 1000);
    DivideRecord(high, upper.rem + 934, 1000);
    DivideRecord(low, hundreds.rem + 67, 100);
    return code / 100000 - 22 != high.rem + low.rem;
}

void __stdcall SetSceneCompletionCode(SceneCompletionTimingView *self, int seconds, int hundredths)
{
    unsigned int value = (static_cast<unsigned int>(seconds) +
        static_cast<unsigned int>(hundredths) + 22u) * 1000u;
    div_t high, low;
    DivideRecord(high, static_cast<int>(static_cast<unsigned int>(seconds) + 66u), 1000);
    value += static_cast<unsigned int>(high.rem);
    value *= 100u;
    DivideRecord(low, static_cast<int>(static_cast<unsigned int>(hundredths) + 33u), 100);
    self->recordCode = static_cast<int>(value + static_cast<unsigned int>(low.rem));
}
