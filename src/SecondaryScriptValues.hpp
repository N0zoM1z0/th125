#pragma once
#include "SecondaryScriptCore.hpp"

struct SecondaryInstruction
{
    int time;
    short opcode;
    unsigned short bytes, references;
    unsigned char difficulty, arguments;
    unsigned int unknown00c;
};

// Declaration-only global interface: slot zero is never called by this group.
// No original virtual implementation or concrete class construction is supplied.
struct SecondaryGlobalInterface
{
    virtual void UnknownSlotZero() = 0;
    virtual int ReadGlobalInt(int reference) = 0;
    virtual int *GlobalIntPointer(int reference) = 0;
    virtual float ReadGlobalFloat(int reference) = 0;
    virtual float *GlobalFloatPointer(int reference) = 0;
};

typedef char SecondaryInstructionSize[(sizeof(SecondaryInstruction) == 16) ? 1 : -1];
typedef char SecondaryInstructionReferencesOffset[
    (offsetof(SecondaryInstruction, references) == 8) ? 1 : -1];
typedef char SecondaryGlobalInterfaceSize[
    (sizeof(SecondaryGlobalInterface) == 4) ? 1 : -1];

int __stdcall ReadSecondaryIntReference(SecondaryVm *self, int reference);
float __stdcall ReadSecondaryFloatReference(SecondaryVm *self, float reference);
int __stdcall ReadSecondaryIntArgument(SecondaryVm *self, int index);
float __stdcall ReadSecondaryFloatArgument(SecondaryVm *self, int index);
int *__stdcall SecondaryIntDestination(SecondaryVm *self);
float *__stdcall SecondaryFloatDestination(SecondaryVm *self, int index);
