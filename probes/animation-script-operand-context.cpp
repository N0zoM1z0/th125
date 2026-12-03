// Compile-only integer and float assignment paths from the animation interpreter.
#include "AnimationScriptOperands.hpp"

struct AnimationScriptInstruction
{
    short time, size, opcode;
    unsigned short argumentMask;
    union
    {
        int integer[2];
        float real[2];
    };
};

extern "C" void __stdcall AnimationScriptOperandProbe(AnimationScriptVmOperands *vm,
    AnimationScriptInstruction *instruction)
{
    switch (instruction->opcode)
    {
    case 0:
    {
        int value = (instruction->argumentMask & 2)
            ? ReadAnimationScriptInteger(vm, instruction->integer[1])
            : instruction->integer[1];
        int *output = &instruction->integer[0];
        if (instruction->argumentMask & 1)
            output = ResolveAnimationScriptInteger(vm, output);
        *output = value;
        break;
    }
    case 1:
    {
        float value = instruction->real[1];
        float *output = &instruction->real[0];
        if (instruction->argumentMask & 1)
            output = ResolveAnimationScriptFloat(vm, output);
        *output = value;
        break;
    }
    }
}
