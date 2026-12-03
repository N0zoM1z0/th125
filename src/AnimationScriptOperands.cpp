#include "AnimationScriptOperands.hpp"
#include "Random.hpp"

extern TextRandomStateView g_AnimationRandomState;

int __stdcall ReadAnimationScriptInteger(AnimationScriptVmOperands *vm, int value)
{
    switch (value)
    {
    case 10000: return vm->integerRegisters[0];
    case 10001: return vm->integerRegisters[1];
    case 10002: return vm->integerRegisters[2];
    case 10003: return vm->integerRegisters[3];
    case 10004: return static_cast<int>(vm->floatRegisters[0]);
    case 10005: return static_cast<int>(vm->floatRegisters[1]);
    case 10006: return static_cast<int>(vm->floatRegisters[2]);
    case 10007: return static_cast<int>(vm->floatRegisters[3]);
    case 10008: return vm->integerParameters[0];
    case 10009: return vm->integerParameters[1];
    case 10022:
        return NextRandom32(vm->flags2 & 2 ? &g_AnimationRandomState : &g_TextRandomState);
    default: return value;
    }
}

float *__stdcall ResolveAnimationScriptFloat(AnimationScriptVmOperands *vm, float *operand)
{
    switch (static_cast<int>(*operand))
    {
    case 10004: return &vm->floatRegisters[0];
    case 10005: return &vm->floatRegisters[1];
    case 10006: return &vm->floatRegisters[2];
    case 10007: return &vm->floatRegisters[3];
    case 10013: return &vm->origin[0];
    case 10014: return &vm->origin[1];
    case 10015: return &vm->origin[2];
    case 10023: return &vm->rotation[0];
    case 10024: return &vm->rotation[1];
    case 10025: return &vm->rotation[2];
    default: return operand;
    }
}

int *__stdcall ResolveAnimationScriptInteger(AnimationScriptVmOperands *vm, int *operand)
{
    switch (*operand)
    {
    case 10000: return &vm->integerRegisters[0];
    case 10001: return &vm->integerRegisters[1];
    case 10002: return &vm->integerRegisters[2];
    case 10003: return &vm->integerRegisters[3];
    case 10008: return &vm->integerParameters[0];
    case 10009: return &vm->integerParameters[1];
    default: return operand;
    }
}
