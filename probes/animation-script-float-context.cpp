// Compile-only masked float assignment corresponding to interpreter dispatch.
#include "AnimationScriptFloat.hpp"

extern "C" void __stdcall AnimationScriptFloatProbe(AnimationScriptVmOperands *vm,
    float *operands, unsigned int mask)
{
    float value = operands[1];
    if (mask & 2)
        value = ReadAnimationScriptFloat(vm, value);
    float *out = &operands[0];
    if (mask & 1)
        out = ResolveAnimationScriptFloat(vm, out);
    *out = value;
}
