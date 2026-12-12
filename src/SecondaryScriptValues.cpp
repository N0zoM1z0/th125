#include "SecondaryScriptValues.hpp"

inline void *SecondaryStack::RelativeAddress(int offset)
{
    return data + (offset + frame);
}

namespace
{
__forceinline SecondaryGlobalInterface *Globals(SecondaryManager *self)
{
    return reinterpret_cast<SecondaryGlobalInterface *>(self);
}
__forceinline SecondaryValue *Argument(SecondaryVm *self, int index)
{
    return reinterpret_cast<SecondaryValue *>(
        reinterpret_cast<unsigned char *>(self->instruction) + 16) + index;
}
__forceinline unsigned int ReferenceMask(int index)
{
    return 1u << index;
}

// Constant requested types specialize the same reviewed typed-pop operation
// within these native accessors. Failure leaves the caller's seed unchanged.
inline int __stdcall PopValue(SecondaryStack *stack, char requested, void *output)
{
    if (stack->top - 4 < 0)
        return -1;
    stack->top -= 4;
    SecondaryValue *value = static_cast<SecondaryValue *>(output);
    value->bits = *reinterpret_cast<unsigned int *>(stack->data + stack->top);
    if (requested)
    {
        stack->top -= 4;
        char type = static_cast<char>(stack->data[stack->top]);
        if (type != 'f')
        {
            if (type == 'i' && requested == 'f')
                value->real = static_cast<float>(value->integer);
        }
        else if (requested == 'i')
            value->integer = static_cast<int>(value->real);
    }
    return 0;
}
__forceinline bool PopInt(SecondaryStack *stack, int *value)
{
    return PopValue(stack, 'i', value) == 0;
}
__forceinline bool PopFloat(SecondaryStack *stack, float *value)
{
    return PopValue(stack, 'f', value) == 0;
}
__forceinline int PopIntArgument(SecondaryStack *stack, void *output)
{
    int top = stack->top;
    if (top - 4 < 0)
        return -1;
    top -= 4;
    stack->top = top;
    SecondaryValue *value = static_cast<SecondaryValue *>(output);
    value->bits = *reinterpret_cast<unsigned int *>(stack->data + top);
    unsigned int next = static_cast<unsigned int>(top) + 0xfffffffcu;
    top = static_cast<int>(next);
    stack->top = top;
    char type = static_cast<char>(stack->data[top]);
    if (type == 'f')
        value->integer = static_cast<int>(value->real);
    return 0;
}



}

int __stdcall ReadSecondaryIntReference(SecondaryVm *self, int reference)
{
    if (reference >= 0)
        return *static_cast<int *>(self->stack.RelativeAddress(reference));
    if (reference == -1)
    {
        PopInt(&self->stack, &reference);
        return reference;
    }
    SecondaryManager *owner = self->owner;
    return Globals(owner)->ReadGlobalInt(reference);
}

float __stdcall ReadSecondaryFloatReference(SecondaryVm *self, float reference)
{
    if (reference >= 0)
        return *reinterpret_cast<float *>(
            self->stack.data + (self->stack.frame + static_cast<int>(reference)));
    if (reference == -1.0f)
    {
        PopFloat(&self->stack, &reference);
        return reference;
    }
    SecondaryManager *owner = self->owner;
    return Globals(owner)->ReadGlobalFloat(static_cast<int>(reference));
}

int __stdcall ReadSecondaryIntArgument(SecondaryVm *self, int index)
{
    if (self->instruction->references & ReferenceMask(index))
    {
        int reference = Argument(self, index)->integer;
        if (reference >= 0)
            return *reinterpret_cast<int *>(self->stack.data + (self->stack.frame + reference));
        if (reference == -1)
        {
            PopIntArgument(&self->stack, &index);
            return index;
        }
        SecondaryManager *owner = self->owner;
        return Globals(owner)->ReadGlobalInt(reference);
    }
    return Argument(self, index)->integer;
}

float __stdcall ReadSecondaryFloatArgument(SecondaryVm *self, int index)
{
    SecondaryValue result;
    result.integer = index;
    if (self->instruction->references & ReferenceMask(index))
    {
        SecondaryValue *argument = Argument(self, index);
        if (argument->real >= 0)
            return *reinterpret_cast<float *>(
                self->stack.data + (self->stack.frame + static_cast<int>(argument->real)));
        if (argument->real == -1.0f)
        {
            PopFloat(&self->stack, &result.real);
            return result.real;
        }
        return Globals(self->owner)->ReadGlobalFloat(static_cast<int>(argument->real));
    }
    return Argument(self, index)->real;
}

int *__stdcall SecondaryIntDestination(SecondaryVm *self)
{
    if (self->instruction->references & 1)
    {
        int reference = Argument(self, 0)->integer;
        if (reference >= 0)
            return static_cast<int *>(self->stack.RelativeAddress(reference));
        SecondaryManager *owner = self->owner;
        return Globals(owner)->GlobalIntPointer(reference);
    }
    return 0;
}

float *__stdcall SecondaryFloatDestination(SecondaryVm *self, int index)
{
    if (self->instruction->references & ReferenceMask(index))
    {
        SecondaryValue *argument = Argument(self, index);
        if (argument->real >= 0)
            return static_cast<float *>(
                self->stack.RelativeAddress(static_cast<int>(argument->real)));
        return Globals(self->owner)->GlobalFloatPointer(static_cast<int>(argument->real));
    }
    return 0;
}
