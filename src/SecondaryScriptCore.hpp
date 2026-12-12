#pragma once
#include <stddef.h>

struct SecondaryInstruction;
struct SecondaryManager;

union SecondaryValue
{
    unsigned int bits;
    int integer;
    float real;
};

struct SecondaryStack
{
    void *RelativeAddress(int offset);
    unsigned char data[4096];
    int top, frame;
};

// The physical stack and owner prefix are common to the secondary script
// accessors. The unobserved remainder of the VM is not modeled here.
struct SecondaryVm
{
    float time;
    SecondaryInstruction *instruction;
    SecondaryStack stack;
    int id;
    SecondaryManager *owner;
};

typedef char SecondaryStackTopOffset[(offsetof(SecondaryStack, top) == 0x1000) ? 1 : -1];
typedef char SecondaryStackFrameOffset[(offsetof(SecondaryStack, frame) == 0x1004) ? 1 : -1];
typedef char SecondaryVmStackOffset[(offsetof(SecondaryVm, stack) == 8) ? 1 : -1];
typedef char SecondaryVmOwnerOffset[(offsetof(SecondaryVm, owner) == 0x1014) ? 1 : -1];
