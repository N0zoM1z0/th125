#pragma once
#include "SecondaryScriptValues.hpp"
#include "SecondaryStackOperations.hpp"
#include "SecondaryProgram.hpp"
#include "BulletUpdate.hpp"
#include "CameraVector.hpp"

// The complete script context. The shared accessors only need the SecondaryVm
// prefix; the interpreter also owns eight scalar tweens and their instructions.
struct SecondaryScriptContext : SecondaryVm
{
    int priority;
    unsigned char difficulty;
    unsigned char unknown101d[3];
    BulletScalarTween tweens[8];
    SecondaryInstruction *tweenInstructions[8];
    unsigned int flags;

    SecondaryScriptContext();
};

struct SecondaryScriptNode
{
    SecondaryScriptContext *context;
    SecondaryScriptNode *next, *previous;

    void InsertAfter(SecondaryScriptNode *head)
    {
        if (head->next)
        {
            next = head->next;
            head->next->previous = this;
        }
        head->next = this;
        previous = head;
    }
};

// The owner prefix the low-level interpreter uses.
struct SecondaryManager : SecondaryGlobalInterface
{
    SecondaryScriptContext *current;
    SecondaryScriptContext root;
    SecondaryProgramView *program;
    SecondaryScriptNode head;
};

typedef char SecondaryScriptContextSize[(sizeof(SecondaryScriptContext) == 0x11a4) ? 1 : -1];
typedef char SecondaryScriptTweenOffset[
    (offsetof(SecondaryScriptContext, tweens) == 0x1020) ? 1 : -1];
typedef char SecondaryManagerHeadOffset[(offsetof(SecondaryManager, head) == 0x11b0) ? 1 : -1];

// The interpreter's own vector: the same FSINCOS body as the camera's.
struct SecondaryVector : CameraVector
{
    void SetPolar(float angle, float magnitude);
};

SecondaryScriptNode *__stdcall FindSecondaryContext(SecondaryManager *owner, int id);
void __stdcall KillSecondaryContexts(SecondaryManager *owner);
int __stdcall CreateSecondaryContext(SecondaryManager *owner, int id, int shift);
int __stdcall CallSecondarySubroutine(SecondaryScriptContext *target,
    SecondaryScriptContext *caller, int shift);
float *__stdcall SecondaryTweenDestination(SecondaryInstruction *instruction,
    SecondaryScriptContext *context);
float __stdcall ScriptArcTangent(float y, float x);
float __stdcall ScriptSquareRoot(float value);
