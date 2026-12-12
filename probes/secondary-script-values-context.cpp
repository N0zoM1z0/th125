#include "SecondaryScriptValues.hpp"

// Independent dynamic inputs preserve each actual accessor. This diagnostic
// address-anchor image supplies no global implementation and is never run.
extern "C" int __stdcall SecondaryScriptValuesProbe(int kind, SecondaryVm *vm,
    int index, float reference)
{
    SecondaryValue result;
    switch (kind)
    {
    case 0: return ReadSecondaryIntReference(vm, index);
    case 1: result.real = ReadSecondaryFloatReference(vm, reference); return result.integer;
    case 2: return ReadSecondaryIntArgument(vm, index);
    case 3: result.real = ReadSecondaryFloatArgument(vm, index); return result.integer;
    case 4: return reinterpret_cast<int>(SecondaryIntDestination(vm));
    case 5: return reinterpret_cast<int>(SecondaryFloatDestination(vm, index));
    }
    return 0;
}
