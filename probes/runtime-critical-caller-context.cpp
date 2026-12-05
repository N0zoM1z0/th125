// Non-runnable caller: the real unlock callers pass sections 2, 4 and 5,
// so neither the runtime owner nor the section index is a link-time constant.
#include "../src/RuntimeCritical.hpp"

extern "C" void __stdcall RuntimeCriticalCallerProbe(MainRuntimeView *self, int index)
{
    LeaveRuntimeCriticalSection(self, index);
}
