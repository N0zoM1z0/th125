#include "SecondaryScriptContext.hpp"
#include "AngleMath.hpp"
#include "StageTimer.hpp"
#include "SecondaryStackOperations.hpp"
#include <math.h>

namespace
{
__forceinline SecondaryValue *Slot(SecondaryScriptContext *target, int cursor)
{
    return reinterpret_cast<SecondaryValue *>(target->stack.data + cursor);
}
__forceinline int ResolveInt(SecondaryScriptContext *caller, int index, int value)
{
    if (caller->instruction->references & (1 << index))
        return ReadSecondaryIntReference(caller, value);
    return value;
}
__forceinline float ResolveFloat(SecondaryScriptContext *caller, int index, float value)
{
    if (caller->instruction->references & (1 << index))
        return ReadSecondaryFloatReference(caller, value);
    return value;
}
__forceinline SecondaryValue *Arguments(SecondaryInstruction *instruction)
{
    return reinterpret_cast<SecondaryValue *>(instruction + 1);
}
}

void __cdecl ScriptMessage(const char *format, ...);

SecondaryScriptContext::SecondaryScriptContext()
{
    stack.top = 0;
    stack.frame = 0;
    for (int i = 0; i < 8; ++i)
        tweens[i].time.flags &= ~1;
    for (int i = 0; i < 8; ++i)
        tweens[i].duration = 0;
}

SecondaryScriptNode *__stdcall FindSecondaryContext(SecondaryManager *owner, int id)
{
    for (SecondaryScriptNode *node = &owner->head; node; node = node->next)
    {
        if (node->context->id == id)
            return node;
    }
    return 0;
}

void __stdcall KillSecondaryContexts(SecondaryManager *owner)
{
    SecondaryScriptNode *node = owner->head.next;
    while (node)
    {
        SecondaryScriptNode *next = node->next;
        node->context->instruction = 0;
        node = next;
    }
}

int __stdcall CreateSecondaryContext(SecondaryManager *owner, int id, int shift)
{
    SecondaryScriptContext *context = new SecondaryScriptContext;
    SecondaryScriptNode *node = new SecondaryScriptNode;
    context->time = 0.0f;
    context->id = id;
    context->owner = owner;
    context->instruction = 0;
    context->difficulty = owner->current->difficulty;
    node->context = context;
    node->next = 0;
    node->previous = 0;
    node->InsertAfter(&owner->head);
    return CallSecondarySubroutine(context, owner->current, shift);
}

// Lays the call's converted arguments above the callee's saved words, links
// the two contexts' frames and enters the named subroutine. The untagged pushes
// expand in place, and give PushSecondaryValue its tag test and convention.
int __stdcall CallSecondarySubroutine(SecondaryScriptContext *target,
    SecondaryScriptContext *caller, int shift)
{
    int offset = Arguments(caller->instruction)[0].integer + shift * 4 + 4;
    int saved = 0;
    const int top = target->stack.top;
    int cursor = top + 12;
    if (!top)
    {
        PushSecondaryValue(&target->stack, 0, &saved);
        cursor = 16;
    }

    for (int i = shift + 1; i < caller->instruction->arguments; ++i)
    {
        const char type = reinterpret_cast<const char *>(Arguments(caller->instruction))[offset];
        if (type != 'f' && type != 'g')
        {
            int value = ResolveInt(caller, i, Arguments(caller->instruction)[
                (offset + sizeof(int)) / sizeof(SecondaryValue)].integer);
            if (reinterpret_cast<const char *>(Arguments(caller->instruction))[offset + 1] == 'f')
                Slot(target, cursor)->real = static_cast<float>(value);
            else
                Slot(target, cursor)->integer = value;
        }
        else
        {
            float value = ResolveFloat(caller, i, Arguments(caller->instruction)[
                (offset + sizeof(int)) / sizeof(SecondaryValue)].real);
            if (reinterpret_cast<const char *>(Arguments(caller->instruction))[offset + 1] == 'f')
                Slot(target, cursor)->real = value;
            else
                Slot(target, cursor)->integer = static_cast<int>(value);
        }
        offset += 8;
        cursor += 4;
    }

    const int frameTop = target->stack.top;
    if (top)
    {
        PopSecondaryValue(&target->stack, 0, &saved);
        target->stack.top = top;
        *reinterpret_cast<int *>(target->stack.data + top - 4) = saved;
    }
    else
    {
        target->stack.top = 4;
    }
    PushSecondaryValue(&target->stack, 0, &frameTop);
    if (top)
    {
        PushSecondaryValue(&target->stack, 0, &caller->time);
        PushSecondaryValue(&target->stack, 0, &caller->instruction);
    }
    else
    {
        const int none = 0;
        PushSecondaryValue(&target->stack, 0, &none);
        PushSecondaryValue(&target->stack, 0, &none);
    }

    SecondaryScriptContext *previous = caller->owner->current;
    caller->owner->current = target;
    SecondaryManager *owner = caller->owner;
    owner->current->instruction = FindSecondarySubroutine(owner->program,
        reinterpret_cast<const char *>(&Arguments(caller->instruction)[1]));
    owner->current->time = 0.0f;
    if (!owner->current->instruction)
    {
        ScriptMessage(reinterpret_cast<const char *>(&Arguments(caller->instruction)[1]));
        caller->instruction = 0;
        return -1;
    }
    caller->owner->current = previous;
    return 0;
}

float *__stdcall SecondaryTweenDestination(SecondaryInstruction *instruction,
    SecondaryScriptContext *context)
{
    if (instruction->references & 2)
    {
        SecondaryValue *argument = Arguments(instruction) + 1;
        if (argument->real >= 0)
            return reinterpret_cast<float *>(context->stack.data
                + (context->stack.frame + static_cast<int>(argument->real)));
        return reinterpret_cast<SecondaryGlobalInterface *>(context->owner)
            ->GlobalFloatPointer(static_cast<int>(argument->real));
    }
    return 0;
}

__declspec(noinline) float __stdcall ScriptArcTangent(float y, float x)
{
    return atan2f(y, x);
}

__declspec(noinline) float __stdcall ScriptSquareRoot(float value)
{
    return sqrtf(value);
}

void SecondaryVector::SetPolar(float angle, float magnitude)
{
    __asm
    {
        mov eax, this
        fld angle
        fsincos
        fmul magnitude
        fstp dword ptr [eax]
        fmul magnitude
        fstp dword ptr [eax + 4]
    }
}
