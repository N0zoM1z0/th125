#include "SecondaryStackOperations.hpp"
#include <string.h>

namespace
{
__forceinline int Add(int left, int right)
{
    return static_cast<int>(static_cast<unsigned int>(left) + right);
}
__forceinline void PushRaw(SecondaryStack *stack, unsigned int value)
{
    if (Add(stack->top, 4) < 4096)
    {
        *reinterpret_cast<unsigned int *>(stack->data + stack->top) = value;
        stack->top = Add(stack->top, 4);
    }
}
__forceinline void Store(SecondaryStack *stack, const void *source, size_t size)
{
    memcpy(stack->data + stack->top, source, size);
    stack->top = Add(stack->top, 4);
}
}

int __stdcall PushSecondaryValue(SecondaryStack *self, char type, const void *value)
{
    if (Add(self->top, 4) >= 4096)
        return -1;
    if (type)
    {
        self->data[self->top] = type;
        self->top = Add(self->top, 4);
    }
    Store(self, value, sizeof(unsigned int));
    return 0;
}

int __stdcall PopSecondaryValue(SecondaryStack *self, char requested, void *output)
{
    if (self->top - 4 < 0)
        return -1;
    self->top -= 4;
    SecondaryValue *value = static_cast<SecondaryValue *>(output);
    value->bits = *reinterpret_cast<unsigned int *>(self->data + self->top);
    if (requested)
    {
        self->top -= 4;
        char type = static_cast<char>(self->data[self->top]);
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

int __stdcall BeginSecondaryStackFrame(SecondaryStack *self, int bytes)
{
    int previous = self->top;
    int top = Add(previous, bytes);
    if (top >= 4096) return -1;
    self->top = top;
    PushRaw(self, self->frame);
    self->frame = previous;
    return 0;
}

int __stdcall EndSecondaryStackFrame(SecondaryStack *self)
{
    int previous = self->frame;
    if (self->top - 4 >= 0)
    {
        self->top -= 4;
        self->frame = *reinterpret_cast<int *>(self->data + self->top);
    }
    self->top = previous;
    return 0;
}
