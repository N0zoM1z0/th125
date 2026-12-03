#pragma once
#include <stddef.h>

// Partial animation VM view for operand decoding and write destinations.
struct AnimationScriptVmOperands
{
    unsigned char prefix[0x24];
    float rotation[3];
    unsigned char beforeRegisters[0x404 - 0x30];
    int integerRegisters[4];
    float floatRegisters[4];
    int integerParameters[2];
    float origin[3];
    unsigned char beforeFlags[0x488 - 0x438];
    unsigned int flags2;
};

typedef char AnimationOperandRotationOffset[(offsetof(AnimationScriptVmOperands, rotation) == 0x24) ? 1 : -1];
typedef char AnimationOperandIntegerOffset[(offsetof(AnimationScriptVmOperands, integerRegisters) == 0x404) ? 1 : -1];
typedef char AnimationOperandFloatOffset[(offsetof(AnimationScriptVmOperands, floatRegisters) == 0x414) ? 1 : -1];
typedef char AnimationOperandParameterOffset[(offsetof(AnimationScriptVmOperands, integerParameters) == 0x424) ? 1 : -1];
typedef char AnimationOperandOriginOffset[(offsetof(AnimationScriptVmOperands, origin) == 0x42c) ? 1 : -1];
typedef char AnimationOperandFlagsOffset[(offsetof(AnimationScriptVmOperands, flags2) == 0x488) ? 1 : -1];

int __stdcall ReadAnimationScriptInteger(AnimationScriptVmOperands *vm, int value);
int *__stdcall ResolveAnimationScriptInteger(AnimationScriptVmOperands *vm, int *operand);
float *__stdcall ResolveAnimationScriptFloat(AnimationScriptVmOperands *vm, float *operand);
