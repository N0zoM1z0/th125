#pragma once
#include "SecondaryScriptCore.hpp"

struct SecondarySubroutine
{
    const char *name;
    unsigned char *body;
};

// Reviewed program prefix. The extension implementation and remaining
// storage are not yet modeled; this view is never constructed by a probe.
struct SecondaryProgramView
{
    virtual int Install(void *data);
    virtual int ProcessExtension(void *data);
    int fileCount, subroutineCount;
    void *files[32];
    SecondarySubroutine *subroutines;
};
typedef char SecondaryProgramCountOffset[(offsetof(SecondaryProgramView, subroutineCount) == 8) ? 1 : -1];
typedef char SecondaryProgramTableOffset[(offsetof(SecondaryProgramView, subroutines) == 0x8c) ? 1 : -1];

struct SecondaryManagerProgramView
{
    const void *vtable;
    SecondaryVm *current;
    unsigned char unknown008[0x11ac - 8];
    SecondaryProgramView *program;

    int Initialize(SecondaryProgramView *source, const char *name);
    int Select(SecondaryProgramView *source, const char *name);
};
typedef char SecondaryManagerProgramOffset[(offsetof(SecondaryManagerProgramView, program) == 0x11ac) ? 1 : -1];

SecondaryInstruction *__stdcall FindSecondarySubroutine(SecondaryProgramView *self, const char *name);
