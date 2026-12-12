#include "SecondaryStackOperations.hpp"

extern "C" int __stdcall SecondaryStackOperationsProbe(int operation,
    SecondaryStack *stack, char type, void *value, int bytes)
{
    switch (operation)
    {
    case 0: return PushSecondaryValue(stack, type, value);
    case 1: return PopSecondaryValue(stack, type, value);
    case 2: return BeginSecondaryStackFrame(stack, bytes);
    case 3: return EndSecondaryStackFrame(stack);
    }
    return -1;
}
