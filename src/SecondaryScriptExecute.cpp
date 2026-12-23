#include "SecondaryScriptContext.hpp"
#include "AngleMath.hpp"
#include "PlayerPhotoEffects.hpp"

template<class Value> struct AnimationTween;
void __stdcall ResetStageScalarTweenTime(AnimationTween<float> *self);
float __stdcall AnimationSine(float angle);
float __stdcall AnimationCosine(float angle);

namespace
{
// PopSecondaryValue as the interpreter inlines it: a failed pop leaves the
// destination alone, and a zero type skips the tag word.
__forceinline void Pop(SecondaryStack *stack, char requested, void *output)
{
    if (stack->top - 4 < 0)
        return;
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
}
__forceinline void PopInt(SecondaryStack *stack, int *value)
{
    Pop(stack, 'i', value);
}
__forceinline void PopFloat(SecondaryStack *stack, float *value)
{
    Pop(stack, 'f', value);
}
__forceinline SecondaryValue *Arguments(SecondaryInstruction *instruction)
{
    return reinterpret_cast<SecondaryValue *>(instruction + 1);
}
__forceinline float Square(double v)
{
    return static_cast<float>(v * v);
}
}

#define INT_ARGUMENT(index) ReadSecondaryIntArgument(context, index)
#define FLOAT_ARGUMENT(index) ReadSecondaryFloatArgument(context, index)
#define PUSH_INT(value) PushSecondaryValue(&context->stack, 'i', &value)
#define PUSH_FLOAT(value) PushSecondaryValue(&context->stack, 'f', &value)
#define INT_BINARY(operation) \
    { \
        int right; \
        PopInt(&context->stack, &right); \
        int left; \
        PopInt(&context->stack, &left); \
        operation; \
    }
#define FLOAT_BINARY(operation) \
    { \
        float right; \
        PopFloat(&context->stack, &right); \
        float left; \
        PopFloat(&context->stack, &left); \
        operation; \
    }
#define INT_PAIR(expression) \
    INT_BINARY(int result = expression; PUSH_INT(result))
#define FLOAT_PAIR(expression) \
    FLOAT_BINARY(int result = expression; PUSH_INT(result))

namespace EnemyPhoto
{
int __stdcall StepEnemyScript(SecondaryVm *base, float frames)
{
    SecondaryScriptContext *context = static_cast<SecondaryScriptContext *>(base);
    if (!context->instruction)
        goto stop;

    while (context->instruction->time <= context->time)
    {
        if (context->difficulty & context->instruction->difficulty)
        {
            switch (context->instruction->opcode)
            {
            case 10:
            {
                EndSecondaryStackFrame(&context->stack);
                if (!context->stack.top)
                    goto stop;
                int top;
                Pop(&context->stack, 0, &context->instruction);
                Pop(&context->stack, 0, &context->time);
                Pop(&context->stack, 0, &top);
                context->stack.top = top;
                if (!context->instruction)
                    goto failed;
                break;
            }
            case 15:
                CreateSecondaryContext(context->owner, -1, 0);
                break;
            case 21:
                KillSecondaryContexts(context->owner);
                break;
            case 16:
            {
                SecondaryValue *arguments = Arguments(context->instruction);
                int id = arguments[(arguments[0].integer + 4) / sizeof(SecondaryValue)].integer;
                if (context->instruction->references & 2)
                    CreateSecondaryContext(context->owner,
                        ReadSecondaryIntReference(context, id), 1);
                else
                    CreateSecondaryContext(context->owner, id, 1);
                break;
            }
            case 17:
            {
                SecondaryScriptNode *node =
                    FindSecondaryContext(context->owner, INT_ARGUMENT(0));
                if (node)
                    node->context->instruction = 0;
                break;
            }
            case 18:
            {
                SecondaryScriptNode *node =
                    FindSecondaryContext(context->owner, INT_ARGUMENT(0));
                if (node)
                    node->context->flags |= 1;
                break;
            }
            case 19:
            {
                SecondaryScriptNode *node =
                    FindSecondaryContext(context->owner, INT_ARGUMENT(0));
                if (node)
                    node->context->flags &= ~1;
                break;
            }
            case 20:
            {
                SecondaryScriptNode *node =
                    FindSecondaryContext(context->owner, INT_ARGUMENT(0));
                if (node)
                {
                    SecondaryScriptContext *target = node->context;
                    target->priority = INT_ARGUMENT(1);
                }
                break;
            }
            case 11:
                if (CallSecondarySubroutine(context, context, 0))
                    goto failed;
                continue;

            case 14:
            {
                int condition;
                PopInt(&context->stack, &condition);
                if (condition)
                    goto jump;
                break;
            }
            case 13:
            {
                int condition;
                PopInt(&context->stack, &condition);
                if (condition)
                    break;
            }
            case 12:
            jump:
                context->time = static_cast<float>(Arguments(context->instruction)[1].integer);
                context->instruction = reinterpret_cast<SecondaryInstruction *>(
                    reinterpret_cast<unsigned char *>(context->instruction)
                    + Arguments(context->instruction)[0].integer);
                continue;

            case 83:
                context->time -= INT_ARGUMENT(0);
                break;
            case 40:
                BeginSecondaryStackFrame(&context->stack, INT_ARGUMENT(0));
                break;
            case 41:
                EndSecondaryStackFrame(&context->stack);
                break;
            case 42:
            {
                int value = INT_ARGUMENT(0);
                PUSH_INT(value);
                break;
            }
            case 43:
            {
                int *destination = SecondaryIntDestination(context);
                PopInt(&context->stack, destination);
                break;
            }
            case 44:
            {
                float value = FLOAT_ARGUMENT(0);
                PUSH_FLOAT(value);
                break;
            }
            case 45:
            {
                float *destination = SecondaryFloatDestination(context, 0);
                PopFloat(&context->stack, destination);
                break;
            }

            case 50:
                INT_BINARY(left += right; PUSH_INT(left))
                break;
            case 52:
                INT_BINARY(left -= right; PUSH_INT(left))
                break;
            case 54:
                INT_BINARY(left *= right; PUSH_INT(left))
                break;
            case 56:
                INT_BINARY(left /= right; PUSH_INT(left))
                break;
            case 58:
                INT_BINARY(left %= right; PUSH_INT(left))
                break;
            case 51:
                FLOAT_BINARY(left += right; PUSH_FLOAT(left))
                break;
            case 53:
                FLOAT_BINARY(left -= right; PUSH_FLOAT(left))
                break;
            case 55:
                FLOAT_BINARY(left *= right; PUSH_FLOAT(left))
                break;
            case 57:
                FLOAT_BINARY(left /= right; PUSH_FLOAT(left))
                break;
            case 59:
                INT_PAIR(left == right)
                break;
            case 61:
                INT_PAIR(left != right)
                break;
            case 63:
                INT_PAIR(left < right)
                break;
            case 65:
                INT_PAIR(left <= right)
                break;
            case 67:
                INT_PAIR(left > right)
                break;
            case 69:
                INT_PAIR(left >= right)
                break;
            case 71:
            {
                int value;
                PopInt(&context->stack, &value);
                int result = !value;
                PUSH_INT(result);
                break;
            }
            case 60:
                FLOAT_PAIR(left == right)
                break;
            case 62:
                FLOAT_PAIR(left != right)
                break;
            case 64:
                FLOAT_PAIR(left < right)
                break;
            case 66:
                FLOAT_PAIR(left <= right)
                break;
            case 68:
                FLOAT_PAIR(left > right)
                break;
            case 70:
                FLOAT_PAIR(left >= right)
                break;
            case 72:
            {
                float value;
                PopFloat(&context->stack, &value);
                int result = value == 0.0f;
                PUSH_INT(result);
                break;
            }
            case 73:
                INT_PAIR(left || right)
                break;
            case 74:
                INT_PAIR(left && right)
                break;
            case 75:
                INT_PAIR(left ^ right)
                break;
            case 76:
                INT_PAIR(left | right)
                break;
            case 77:
                INT_PAIR(left & right)
                break;
            case 84:
            {
                int value;
                PopInt(&context->stack, &value);
                int negated = -value;
                PUSH_INT(negated);
                break;
            }
            case 85:
            {
                float value;
                PopFloat(&context->stack, &value);
                value = -value;
                PUSH_FLOAT(value);
                break;
            }
            case 78:
            {
                int value = INT_ARGUMENT(0);
                *SecondaryIntDestination(context) = value - 1;
                PUSH_INT(value);
                break;
            }
            case 79:
            {
                float value;
                PopFloat(&context->stack, &value);
                float result = AnimationSine(value);
                PUSH_FLOAT(result);
                break;
            }
            case 88:
            {
                float value;
                PopFloat(&context->stack, &value);
                float result = ScriptSquareRoot(value);
                PUSH_FLOAT(result);
                break;
            }
            case 80:
            {
                float value;
                PopFloat(&context->stack, &value);
                float result = AnimationCosine(value);
                PUSH_FLOAT(result);
                break;
            }
            case 81:
            {
                float angle = NormalizeAngle(FLOAT_ARGUMENT(2));
                float radius = FLOAT_ARGUMENT(3);
                SecondaryVector point;
                point.SetPolar(angle, radius);
                *SecondaryFloatDestination(context, 0) = point.x;
                *SecondaryFloatDestination(context, 1) = point.y;
                break;
            }
            case 86:
            {
                float x = FLOAT_ARGUMENT(1);
                float y = FLOAT_ARGUMENT(2);
                *SecondaryFloatDestination(context, 0) =
                    Square(x) + Square(y);
                break;
            }
            case 82:
            {
                float angle = NormalizeAngle(FLOAT_ARGUMENT(0));
                *SecondaryFloatDestination(context, 0) = angle;
                break;
            }
            case 87:
            {
                float x1 = FLOAT_ARGUMENT(1);
                float y1 = FLOAT_ARGUMENT(2);
                float x2 = FLOAT_ARGUMENT(3);
                float y2 = FLOAT_ARGUMENT(4);
                float *destination = SecondaryFloatDestination(context, 0);
                *destination = ScriptArcTangent(y2 - y1, x2 - x1);
                break;
            }
            case 89:
            {
                float reference = FLOAT_ARGUMENT(1);
                float angle = FLOAT_ARGUMENT(2);
                float *destination = SecondaryFloatDestination(context, 0);
                *destination = SecondaryAngleDifference(angle, reference);
                break;
            }
            case 90:
            {
                CameraVector offset;
                offset.x = FLOAT_ARGUMENT(2);
                offset.y = FLOAT_ARGUMENT(3);
                float angle = NormalizeAngle(FLOAT_ARGUMENT(4));
                CameraVector rotated;
                RotatePhotoVector(&rotated, &offset, angle);
                *SecondaryFloatDestination(context, 0) = rotated.x;
                *SecondaryFloatDestination(context, 1) = rotated.y;
                break;
            }
            case 91:
            {
                int slot = INT_ARGUMENT(0);
                context->tweenInstructions[slot] = context->instruction;
                StepBulletScale(&context->tweens[slot]);
                context->tweens[slot].duration = INT_ARGUMENT(2);
                context->tweens[slot].mode = INT_ARGUMENT(3);
                float initial = FLOAT_ARGUMENT(4);
                float target = FLOAT_ARGUMENT(5);
                context->tweens[slot].initial = initial;
                context->tweens[slot].target = target;
                context->tweens[slot].control1 = 0.0f;
                context->tweens[slot].control2 = 0.0f;
                ResetStageScalarTweenTime(
                    reinterpret_cast<AnimationTween<float> *>(&context->tweens[slot]));
                break;
            }
            case 92:
            {
                int slot = INT_ARGUMENT(0);
                context->tweenInstructions[slot] = context->instruction;
                StepBulletScale(&context->tweens[slot]);
                context->tweens[slot].duration = INT_ARGUMENT(2);
                context->tweens[slot].mode = INT_ARGUMENT(3);
                float initial = FLOAT_ARGUMENT(4);
                float target = FLOAT_ARGUMENT(5);
                context->tweens[slot].initial = initial;
                context->tweens[slot].target = target;
                float control1 = FLOAT_ARGUMENT(6);
                float control2 = FLOAT_ARGUMENT(7);
                context->tweens[slot].control1 = control1;
                context->tweens[slot].control2 = control2;
                ResetStageScalarTweenTime(
                    reinterpret_cast<AnimationTween<float> *>(&context->tweens[slot]));
                break;
            }

            case 1:
                goto stop;
            case 0:
            case 30:
                break;

            default:
                if (context->owner->ExecuteInstruction() == -1)
                    goto update;
                break;
            }
        }
        context->instruction = reinterpret_cast<SecondaryInstruction *>(
            reinterpret_cast<unsigned char *>(context->instruction)
            + context->instruction->bytes);
    }
    context->time += frames;

update:
    for (int i = 0; i < 8; ++i)
    {
        if (context->tweens[i].duration)
        {
            float *destination =
                SecondaryTweenDestination(context->tweenInstructions[i], context);
            *destination = StepBulletScale(&context->tweens[i]);
        }
    }
    return 0;

stop:
    context->instruction = 0;
failed:
    return -1;
}
}
