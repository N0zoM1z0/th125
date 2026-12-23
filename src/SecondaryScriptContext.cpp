#include "SecondaryScriptContext.hpp"
#include "AngleMath.hpp"
#include "StageTimer.hpp"
#include <math.h>

namespace
{
__forceinline void PushRaw(SecondaryStack *stack, unsigned int value)
{
    if (stack->top + 4 < 4096)
    {
        *reinterpret_cast<unsigned int *>(stack->data + stack->top) = value;
        stack->top += 4;
    }
}
__forceinline void PopRaw(SecondaryStack *stack, int *value)
{
    if (stack->top - 4 >= 0)
    {
        stack->top -= 4;
        *value = *reinterpret_cast<int *>(stack->data + stack->top);
    }
}
__forceinline SecondaryValue *Arguments(SecondaryInstruction *instruction)
{
    return reinterpret_cast<SecondaryValue *>(instruction + 1);
}
__forceinline unsigned char *Bytes(SecondaryInstruction *instruction)
{
    return reinterpret_cast<unsigned char *>(instruction);
}
}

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
    for (SecondaryScriptNode *node = owner->head.next; node; node = node->next)
        node->context->instruction = 0;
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
// the two contexts' frames and enters the named subroutine. Saving the caller's
// time through the typed push also reproduces that helper's native convention.
int __stdcall CallSecondarySubroutine(SecondaryScriptContext *target,
    SecondaryScriptContext *caller, int shift)
{
    int offset = Arguments(caller->instruction)[0].integer + shift * 4 + 4;
    int saved = 0;
    const int top = target->stack.top;
    int cursor = top ? top + 12 : 0;
    if (!top)
    {
        PushRaw(&target->stack, 0);
        cursor = 16;
    }

    for (int i = shift + 1; i < caller->instruction->arguments; ++i)
    {
        const char type = Bytes(caller->instruction)[offset + 16];
        SecondaryValue *output =
            reinterpret_cast<SecondaryValue *>(target->stack.data + cursor);
        if (type != 'f' && type != 'g')
        {
            int value = *reinterpret_cast<int *>(Bytes(caller->instruction) + offset + 20);
            if (caller->instruction->references & (1 << i))
                value = ReadSecondaryIntReference(caller, value);
            if (Bytes(caller->instruction)[offset + 17] == 'f')
                output->real = static_cast<float>(value);
            else
                output->integer = value;
        }
        else
        {
            float value = *reinterpret_cast<float *>(Bytes(caller->instruction) + offset + 20);
            if (caller->instruction->references & (1 << i))
                value = ReadSecondaryFloatReference(caller, value);
            if (Bytes(caller->instruction)[offset + 17] == 'f')
                output->real = value;
            else
                output->integer = static_cast<int>(value);
        }
        cursor += 4;
        offset += 8;
    }

    const int frameTop = target->stack.top;
    if (top)
    {
        PopRaw(&target->stack, &saved);
        target->stack.top = top;
        *reinterpret_cast<int *>(target->stack.data + top - 4) = saved;
    }
    else
    {
        target->stack.top = 4;
    }
    PushRaw(&target->stack, frameTop);
    if (top)
    {
        PushSecondaryValue(&target->stack, 0, &caller->time);
        PushRaw(&target->stack, reinterpret_cast<unsigned int>(caller->instruction));
    }
    else
    {
        PushRaw(&target->stack, 0);
        PushRaw(&target->stack, 0);
    }

    SecondaryScriptContext *previous = caller->owner->current;
    caller->owner->current = target;
    SecondaryManager *owner = caller->owner;
    owner->current->instruction = FindSecondarySubroutine(owner->program,
        reinterpret_cast<const char *>(&Arguments(caller->instruction)[1]));
    owner->current->time = 0.0f;
    if (!owner->current->instruction)
    {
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
        const float reference = Arguments(instruction)[1].real;
        if (reference >= 0)
            return reinterpret_cast<float *>(context->stack.data
                + (context->stack.frame + static_cast<int>(reference)));
        return reinterpret_cast<SecondaryGlobalInterface *>(context->owner)
            ->GlobalFloatPointer(static_cast<int>(reference));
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
