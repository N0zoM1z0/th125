#include "AnimationScriptExecute.hpp"
#include "AngleMath.hpp"
#include "AnimationQuadByMode.hpp"
#include "AnimationQuadNormalize.hpp"
#include "AnimationRuntime.hpp"
#include "AnimationScriptFloat.hpp"
#include "AnimationScriptRandom.hpp"
#include "AnimationSpriteSelect.hpp"
#include "AnimationVmLookup.hpp"
#include "AnimationVmPlacement.hpp"
#include "BulletUpdate.hpp"
#include "DebugText.hpp"
#include "Random.hpp"
#include "SceneLifecycle.hpp"
#include "StageTimerAdd.hpp"
#include <math.h>

extern TextRandomStateView g_AnimationRandomState;
extern BulletVectorView g_BulletTweenZero;
extern CameraVector g_AnimationSharedOffset;
extern SceneLifecycleView *g_SceneController;

namespace
{
__forceinline AnimationScriptVmOperands *Operands(AnimationScriptVm *vm)
{
    return reinterpret_cast<AnimationScriptVmOperands *>(vm);
}

__forceinline CreatedAnimationVmView *Created(AnimationScriptVm *vm)
{
    return reinterpret_cast<CreatedAnimationVmView *>(vm);
}

__forceinline int *IntegerDestination(AnimationScriptVm *vm,
    AnimationScriptInstruction *instruction)
{
    int *destination = &instruction->arguments[0].i;
    if (instruction->argumentFlags & 1)
        destination = ResolveAnimationScriptInteger(Operands(vm), destination);
    return destination;
}

__forceinline float *FloatDestination(AnimationScriptVm *vm,
    AnimationScriptInstruction *instruction)
{
    float *destination = &instruction->arguments[0].f;
    if (instruction->argumentFlags & 1)
        destination = ResolveAnimationScriptFloat(Operands(vm), destination);
    return destination;
}

__forceinline void StoreScreenUv(const CameraVector *point, AnimationFloatPair *out)
{
    out->x = static_cast<float>(point->x / 640.0);
    out->y = static_cast<float>(point->y / 480.0);
    if (out->x < 0.0f)
        out->x = 0.0f;
    if (out->y < 0.0f)
        out->y = 0.0f;
}

__forceinline CameraVector MakeVector(float x, float y, float z)
{
    CameraVector value = {x, y, z};
    return value;
}
}

#define SCRIPT_ZERO reinterpret_cast<const CameraVector &>(g_BulletTweenZero)
#define INSTRUCTION_BYTES(value) reinterpret_cast<unsigned char *>(value)
#define INT_VALUE(n) \
    (instruction->argumentFlags & (1 << (n)) \
        ? ReadAnimationScriptInteger(Operands(vm), instruction->arguments[n].i) \
        : instruction->arguments[n].i)
#define FLOAT_VALUE(n) \
    (instruction->argumentFlags & (1 << (n)) \
        ? ReadAnimationScriptFloat(Operands(vm), instruction->arguments[n].f) \
        : instruction->arguments[n].f)
#define INT_DESTINATION() IntegerDestination(vm, instruction)
#define FLOAT_DESTINATION() FloatDestination(vm, instruction)
#define JUMP(timeIndex, offsetIndex) \
    { \
        SetStageTimer(&vm->scriptTime, instruction->arguments[timeIndex].i); \
        vm->cursor = reinterpret_cast<AnimationScriptInstruction *>( \
            vm->scriptBegin + instruction->arguments[offsetIndex].i); \
        continue; \
    }
#define SPAWN_CHILD(flags) \
    CreateChildDocumentAnimation(vm->document, INT_VALUE(0), Created(vm), flags)
#define EFFECT_PAIR(mode) \
    vm->bits.drawMode = mode; \
    vm->scriptSize.x = FLOAT_VALUE(0); \
    vm->scriptSize.y = FLOAT_VALUE(1)

// Runs the VM's script up to its current time, then advances its interpolators.
int AnimationVmView::Advance()
{
    AnimationScriptVm *vm = reinterpret_cast<AnimationScriptVm *>(this);
    if (!vm->cursor) return 1;
    if (vm->bits.frozen) return 0;

    const float savedScale = g_AnimationTimeScale;
    if (vm->bits2.ownTimeScale) g_AnimationTimeScale = 1.0f;

    AnimationScriptInstruction *instruction;
    short interrupt = vm->pendingInterrupt;
    if (interrupt) goto scan;
    if (vm->bits2.pauseMode == 1 && g_SceneController
        && (g_SceneController->flags & 2))
        return 0;

    while ((instruction = vm->cursor), instruction->time <= vm->scriptTime.current)
    {
        int sprite;
        switch (instruction->opcode)
        {
        case 4:
            SetStageTimer(&vm->scriptTime, instruction->arguments[1].i);
            vm->cursor = reinterpret_cast<AnimationScriptInstruction *>(
                vm->scriptBegin + instruction->arguments[0].i);
            continue;
        case 5:
            --*INT_DESTINATION();
            if (INT_VALUE(0) <= 0) break;
            JUMP(2, 1)
        case 69:
            vm->bits.visible = 0;
        case 63:
        {
            interrupt = vm->pendingInterrupt;
            if (!interrupt)
            {
                vm->bits.waiting = 1;
            holdTimer:
                AddStageTimer(&vm->scriptTime, -1.0f);
                goto update;
            }
        scan:
            AnimationScriptInstruction *fallback = 0;
            AnimationScriptInstruction *marker =
                reinterpret_cast<AnimationScriptInstruction *>(vm->scriptBegin);
            while (!(marker->opcode == 64 && interrupt == marker->arguments[0].i)
                && marker->opcode != -1)
            {
                if (marker->opcode == 64 && marker->arguments[0].i == -1) fallback = marker;
                marker = reinterpret_cast<AnimationScriptInstruction *>(
                    INSTRUCTION_BYTES(marker) + marker->size);
            }
            vm->bits.waiting = 0;
            vm->pendingInterrupt = 0;
            if (marker->opcode != 64)
            {
                if (!fallback) goto holdTimer;
                marker = fallback;
            }
            CopyStageTimer(&vm->returnTime, vm->scriptTime);
            vm->returnCursor = vm->cursor;
            SetStageTimer(&vm->scriptTime, marker->time);
            vm->cursor = reinterpret_cast<AnimationScriptInstruction *>(
                INSTRUCTION_BYTES(marker) + marker->size);
            vm->bits.visible = 1;
            continue;
        }
        case 81:
            CopyStageTimer(&vm->scriptTime, vm->returnTime);
            vm->cursor = vm->returnCursor;
            continue;

        case 28: if (INT_VALUE(0) == INT_VALUE(1)) goto takeJump; break;
        case 29: if (FLOAT_VALUE(0) == FLOAT_VALUE(1)) goto takeJump; break;
        case 30: if (INT_VALUE(0) != INT_VALUE(1)) goto takeJump; break;
        case 31: if (FLOAT_VALUE(0) != FLOAT_VALUE(1)) goto takeJump; break;
        case 32: if (INT_VALUE(0) < INT_VALUE(1)) goto takeJump; break;
        case 33: if (FLOAT_VALUE(0) < FLOAT_VALUE(1)) goto takeJump; break;
        case 34: if (INT_VALUE(0) <= INT_VALUE(1)) goto takeJump; break;
        case 35: if (FLOAT_VALUE(0) <= FLOAT_VALUE(1)) goto takeJump; break;
        case 36: if (INT_VALUE(0) > INT_VALUE(1)) goto takeJump; break;
        case 37: if (FLOAT_VALUE(0) > FLOAT_VALUE(1)) goto takeJump; break;
        case 38: if (INT_VALUE(0) >= INT_VALUE(1)) goto takeJump; break;
        case 39:
            if (FLOAT_VALUE(0) >= FLOAT_VALUE(1))
            {
            takeJump:
                JUMP(3, 2)
            }
            break;

        case -1:
        case 1:
            vm->bits.visible = 0;
        case 2:
            vm->cursor = 0;
            g_AnimationTimeScale = savedScale;
            return 1;

        case 86:
            vm->bits2.ownTimeScale = INT_VALUE(0);
            break;
        case 88:
            SPAWN_CHILD(0);
            break;
        case 91:
            SPAWN_CHILD(2);
            break;
        case 90:
            SPAWN_CHILD(4);
            break;
        case 92:
            SPAWN_CHILD(6);
            break;
        case 96:
        {
            AnimationVmId id = SPAWN_CHILD(0);
            AnimationScriptVm *child = reinterpret_cast<AnimationScriptVm *>(
                ResolveAnimationVmId(id));
            child->position2.x = FLOAT_VALUE(1);
            child->position2.y = FLOAT_VALUE(2);
            break;
        }
        case 111:
            vm->bits2.pauseMode = INT_VALUE(0);
            break;
        case 97:
        {
            AnimationVmId id = CreatePlacedChildDocumentAnimation(vm->document,
                INT_VALUE(0), Created(vm));
            AnimationScriptVm *child = reinterpret_cast<AnimationScriptVm *>(
                ResolveAnimationVmId(id));
            child->position2.x = FLOAT_VALUE(1);
            child->position2.y = FLOAT_VALUE(2);
            break;
        }
        case 95:
            CreatePlacedChildDocumentAnimation(vm->document, INT_VALUE(0), Created(vm));
            break;

        case 3:
        {
            vm->bits.visible = 1;
            sprite = instruction->arguments[0].i;
            if (vm->spriteCallback)
            {
                if (instruction->argumentFlags & 1)
                    sprite = ReadAnimationScriptInteger(Operands(vm), sprite);
                sprite = vm->spriteCallback(vm, sprite);
            }
            else if (instruction->argumentFlags & 1)
                sprite = ReadAnimationScriptInteger(Operands(vm), sprite);
            goto selectSprite;
        }
        case 102:
        {
            vm->bits.visible = 1;
            if (vm->spriteCallback)
            {
                const int first = INT_VALUE(0);
                const unsigned int count = INT_VALUE(1);
                sprite = vm->spriteCallback(vm,
                    first + NextRandom32(&g_TextRandomState) % count);
            }
            else
            {
                const int first = INT_VALUE(0);
                const unsigned int count = INT_VALUE(1);
                sprite = first + NextRandom32(&g_TextRandomState) % count;
            }
        selectSprite:
            if (sprite < 0)
                SelectPlayerCameraSprite(Created(vm),
                    *reinterpret_cast<AnimationDocumentView **>(
                        reinterpret_cast<unsigned char *>(g_DebugTextManager) + 0x1c83c),
                    0x129);
            else
                SelectPlayerCameraSprite(Created(vm), vm->document, sprite);
            vm->spriteTime = vm->scriptTime.current;
            break;
        }

        case 50:
            vm->scale.x = FLOAT_VALUE(0);
            vm->scale.y = FLOAT_VALUE(1);
            vm->bits.scaleDirty = 1;
            break;
        case 106:
            vm->scale2.x = FLOAT_VALUE(0);
            vm->scale2.y = FLOAT_VALUE(1);
            vm->bits.scale2Dirty = 1;
            break;
        case 51:
            vm->alpha = static_cast<unsigned char>(INT_VALUE(0));
            break;
        case 52:
            vm->red = static_cast<unsigned char>(INT_VALUE(0));
            vm->green = static_cast<unsigned char>(INT_VALUE(1));
            vm->blue = static_cast<unsigned char>(INT_VALUE(2));
            break;
        case 77:
            vm->alpha2 = static_cast<unsigned char>(INT_VALUE(0));
            break;
        case 76:
            vm->red2 = static_cast<unsigned char>(INT_VALUE(0));
            vm->green2 = static_cast<unsigned char>(INT_VALUE(1));
            vm->blue2 = static_cast<unsigned char>(INT_VALUE(2));
            break;
        case 61:
            vm->flags ^= 0x400;
            vm->bits.scaleDirty = 1;
            vm->scale.x = static_cast<float>(vm->scale.x * -1.0);
            break;
        case 62:
            vm->flags ^= 0x800;
            vm->bits.scaleDirty = 1;
            vm->scale.y = static_cast<float>(vm->scale.y * -1.0);
            break;
        case 49:
            vm->rotation.x = FLOAT_VALUE(0);
            vm->rotation.y = FLOAT_VALUE(1);
            vm->rotation.z = FLOAT_VALUE(2);
            vm->bits.rotationDirty = 1;
            break;
        case 53:
            vm->angularVelocity.x = FLOAT_VALUE(0);
            vm->angularVelocity.y = FLOAT_VALUE(1);
            vm->angularVelocity.z = FLOAT_VALUE(2);
            vm->bits.rotationDirty = 1;
            break;
        case 54:
            vm->scaleGrowth.x = FLOAT_VALUE(0);
            vm->scaleGrowth.y = FLOAT_VALUE(1);
            break;
        case 55:
            StartAnimationAlphaTween(vm, INT_VALUE(1), 0, vm->alpha,
                instruction->arguments[0].b);
            break;
        case 66:
            vm->bits.blend = instruction->arguments[0].i;
            break;

        case 48:
            if (!vm->bits.placedByPosition)
                vm->origin = MakeVector(FLOAT_VALUE(0), FLOAT_VALUE(1), FLOAT_VALUE(2));
            else
                vm->position2 = MakeVector(FLOAT_VALUE(0), FLOAT_VALUE(1), FLOAT_VALUE(2));
            break;
        case 75:
            SubtractStageTimer(&vm->scriptTime, INT_VALUE(0));
            break;

        case 72:
            vm->bits.visible = instruction->arguments[0].i;
            break;
        case 65:
            vm->bits.anchorX = instruction->arguments[0].w;
            vm->bits.anchorY = reinterpret_cast<const unsigned short *>(
                &instruction->arguments[0])[1];
            break;
        case 70:
            vm->uvVelocity.x = FLOAT_VALUE(0);
            break;
        case 71:
            vm->uvVelocity.y = FLOAT_VALUE(0);
            break;
        case 73:
            vm->bits.unknown12 = instruction->arguments[0].i;
            break;
        case 74:
            vm->bits.followSharedOffset = instruction->arguments[0].i;
            break;
        case 89:
            vm->bits2.unknown2 = instruction->arguments[0].i;
            break;

        case 56:
        {
            vm->positionTween.duration = INT_VALUE(0);
            vm->positionTween.control1 = SCRIPT_ZERO;
            vm->positionTween.control2 = SCRIPT_ZERO;
            vm->positionTween.mode = instruction->arguments[1].i;
            if (vm->bits.placedByPosition)
                vm->positionTween.initial = vm->position2;
            else
                vm->positionTween.initial = vm->origin;
            vm->positionTween.target = MakeVector(FLOAT_VALUE(2), FLOAT_VALUE(3), FLOAT_VALUE(4));
            ResetStageVectorTweenTime(
                reinterpret_cast<StageVectorTween *>(&vm->positionTween));
            break;
        }
        case 100:
        {
            CameraVector control1, control2;
            control1.x = FLOAT_VALUE(1);
            control1.y = FLOAT_VALUE(2);
            control1.z = FLOAT_VALUE(3);
            control2.x = FLOAT_VALUE(7);
            control2.y = FLOAT_VALUE(8);
            control2.z = FLOAT_VALUE(9);
            vm->positionTween.duration = INT_VALUE(0);
            vm->positionTween.control1 = control1;
            vm->positionTween.control2 = control2;
            vm->positionTween.mode = 8;
            if (vm->bits.placedByPosition)
                vm->positionTween.initial = vm->position2;
            else
                vm->positionTween.initial = vm->origin;
            vm->positionTween.target = MakeVector(FLOAT_VALUE(4), FLOAT_VALUE(5), FLOAT_VALUE(6));
            ResetStageVectorTweenTime(
                reinterpret_cast<StageVectorTween *>(&vm->positionTween));
            break;
        }
        case 57:
        {
            const AnimationColorBytes initial =
                *reinterpret_cast<const AnimationColorBytes *>(&vm->color);
            const AnimationColorBytes target(INT_VALUE(2), INT_VALUE(3), INT_VALUE(4));
            StartAnimationColorTween(vm, INT_VALUE(0), instruction->arguments[1].b,
                &initial, &target);
            break;
        }
        case 58:
        {
            const int target = INT_VALUE(2);
            StartAnimationAlphaTween(vm, INT_VALUE(0), instruction->arguments[1].b,
                vm->alpha, target);
            break;
        }
        case 78:
        {
            const AnimationColorBytes initial =
                *reinterpret_cast<const AnimationColorBytes *>(&vm->color2);
            const AnimationColorBytes target(INT_VALUE(2), INT_VALUE(3), INT_VALUE(4));
            StartAnimationColor2Tween(vm, INT_VALUE(0), instruction->arguments[1].b,
                &initial, &target);
            break;
        }
        case 79:
        {
            const int target = INT_VALUE(2);
            StartAnimationAlpha2Tween(vm, INT_VALUE(0), instruction->arguments[1].b,
                vm->alpha2, target);
            break;
        }
        case 59:
        {
            const CameraVector target = MakeVector(FLOAT_VALUE(2), FLOAT_VALUE(3), FLOAT_VALUE(4));
            vm->rotationTween.duration = INT_VALUE(0);
            vm->rotationTween.control1 = SCRIPT_ZERO;
            vm->rotationTween.control2 = SCRIPT_ZERO;
            vm->rotationTween.mode = instruction->arguments[1].i;
            vm->rotationTween.initial = vm->rotation;
            vm->rotationTween.target = target;
            ResetStageVectorTweenTime(
                reinterpret_cast<StageVectorTween *>(&vm->rotationTween));
            vm->bits.rotationDirty = 1;
            break;
        }
        case 60:
        {
            const AnimationFloatPair target(FLOAT_VALUE(2), FLOAT_VALUE(3));
            StartAnimationScaleTween(vm, INT_VALUE(0), instruction->arguments[1].b,
                &vm->scale, &target);
            vm->bits.scaleDirty = 1;
            break;
        }
        case 107:
        {
            const AnimationFloatPair target(FLOAT_VALUE(2), FLOAT_VALUE(3));
            StartAnimationScale2Tween(vm, INT_VALUE(0), instruction->arguments[1].b,
                &vm->scale2, &target);
            vm->bits.scale2Dirty = 1;
            break;
        }
        case 93:
        {
            const float target = FLOAT_VALUE(2);
            vm->scrollXTween.duration = INT_VALUE(0);
            vm->scrollXTween.control1 = 0.0f;
            vm->scrollXTween.control2 = 0.0f;
            vm->scrollXTween.mode = instruction->arguments[1].i;
            vm->scrollXTween.initial = vm->uvVelocity.x;
            vm->scrollXTween.target = target;
            ResetStageScalarTweenTime(&vm->scrollXTween);
            break;
        }
        case 94:
        {
            const float target = FLOAT_VALUE(2);
            vm->scrollYTween.duration = INT_VALUE(0);
            vm->scrollYTween.control1 = 0.0f;
            vm->scrollYTween.control2 = 0.0f;
            vm->scrollYTween.mode = instruction->arguments[1].i;
            vm->scrollYTween.initial = vm->uvVelocity.y;
            vm->scrollYTween.target = target;
            ResetStageScalarTweenTime(&vm->scrollYTween);
            break;
        }

        case 67:
            vm->bits.drawMode = instruction->arguments[0].i;
            if (vm->bits.drawMode == 10) BuildAnimationWarpEffect(vm);
            break;
        case 83:
            vm->origin = vm->position;
            vm->position.x = 0.0f;
            vm->position.y = 0.0f;
            vm->position.z = 0.0f;
            break;
        case 84:
            vm->bits.drawMode = 9;
            vm->strip = static_cast<AnimationStripVertex *>(
                operator new(INT_VALUE(0) * 2 * sizeof(AnimationStripVertex)));
            break;
        case 101:
            vm->bits.drawMode = 13;
            vm->strip = static_cast<AnimationStripVertex *>(
                operator new(INT_VALUE(0) * 2 * sizeof(AnimationStripVertex)));
            break;
        case 98:
        {
            CameraVector corners[4];
            CalculateAnimationQuadByMode(Created(vm), corners);
            NormalizeAnimationQuadPoint(&corners[0],
                reinterpret_cast<AnimationScreenPoint *>(&vm->uv[0]));
            NormalizeAnimationQuadPoint(&corners[1],
                reinterpret_cast<AnimationScreenPoint *>(&vm->uv[1]));
            NormalizeAnimationQuadPoint(&corners[2],
                reinterpret_cast<AnimationScreenPoint *>(&vm->uv[2]));
            NormalizeAnimationQuadPoint(&corners[3],
                reinterpret_cast<AnimationScreenPoint *>(&vm->uv[3]));
            break;
        }
        case 99:
            vm->bits2.screenUv = INT_VALUE(0);
            break;

        case 103:
            EFFECT_PAIR(0x0e);
            break;
        case 108:
            EFFECT_PAIR(0x12);
            break;
        case 109:
            EFFECT_PAIR(0x13);
            break;
        case 110:
            EFFECT_PAIR(0x14);
            break;
        case 104:
            vm->bits.drawMode = 15;
            vm->scriptSize.x = FLOAT_VALUE(0);
            vm->integerRegisters[0] = INT_VALUE(1);
            break;
        case 105:
            vm->bits.drawMode = 16;
            vm->scriptSize.x = FLOAT_VALUE(0);
            vm->integerRegisters[0] = INT_VALUE(1);
            break;
        case 112:
            vm->bits2.unknown8 = INT_VALUE(0);
            break;

        case 6:
        {
            const int value = INT_VALUE(1);
            *INT_DESTINATION() = value;
            break;
        }
        case 7:
        {
            const float value = FLOAT_VALUE(1);
            float *destination = FLOAT_DESTINATION();
            *destination = value;
            break;
        }
        case 18:
        {
            const int left = INT_VALUE(1), right = INT_VALUE(2);
            *INT_DESTINATION() = left + right;
            break;
        }
        case 19:
        {
            const float left = FLOAT_VALUE(1), right = FLOAT_VALUE(2);
            float *destination = FLOAT_DESTINATION();
            *destination = left + right;
            break;
        }
        case 20:
        {
            const int left = INT_VALUE(1), right = INT_VALUE(2);
            *INT_DESTINATION() = left - right;
            break;
        }
        case 21:
        {
            const float left = FLOAT_VALUE(1), right = FLOAT_VALUE(2);
            float *destination = FLOAT_DESTINATION();
            *destination = left - right;
            break;
        }
        case 22:
        {
            const int left = INT_VALUE(1), right = INT_VALUE(2);
            *INT_DESTINATION() = left * right;
            break;
        }
        case 23:
        {
            const float left = FLOAT_VALUE(1), right = FLOAT_VALUE(2);
            float *destination = FLOAT_DESTINATION();
            *destination = left * right;
            break;
        }
        case 24:
        {
            const int left = INT_VALUE(1), right = INT_VALUE(2);
            *INT_DESTINATION() = left / right;
            break;
        }
        case 25:
        {
            const float left = FLOAT_VALUE(1), right = FLOAT_VALUE(2);
            float *destination = FLOAT_DESTINATION();
            *destination = left / right;
            break;
        }
        case 26:
        {
            const int left = INT_VALUE(1), right = INT_VALUE(2);
            *INT_DESTINATION() = left % right;
            break;
        }
        case 27:
        {
            const float right = FLOAT_VALUE(2);
            float value = FLOAT_VALUE(1);
            value = fmodf(value, right);
            float *destination = FLOAT_DESTINATION();
            *destination = value;
            break;
        }
        case 8:
        {
            const int value = INT_VALUE(1);
            *INT_DESTINATION() += value;
            break;
        }
        case 9:
        {
            const float value = FLOAT_VALUE(1);
            float *destination = FLOAT_DESTINATION();
            *destination += value;
            break;
        }
        case 10:
        {
            const int value = INT_VALUE(1);
            *INT_DESTINATION() -= value;
            break;
        }
        case 11:
        {
            const float value = FLOAT_VALUE(1);
            float *destination = FLOAT_DESTINATION();
            *destination -= value;
            break;
        }
        case 12:
        {
            const int value = INT_VALUE(1);
            *INT_DESTINATION() *= value;
            break;
        }
        case 13:
        {
            const float value = FLOAT_VALUE(1);
            float *destination = FLOAT_DESTINATION();
            *destination *= value;
            break;
        }
        case 14:
        {
            const int value = INT_VALUE(1);
            *INT_DESTINATION() /= value;
            break;
        }
        case 15:
        {
            const float value = FLOAT_VALUE(1);
            float *destination = FLOAT_DESTINATION();
            *destination /= value;
            break;
        }
        case 16:
        {
            const int value = INT_VALUE(1);
            *INT_DESTINATION() %= value;
            break;
        }
        case 17:
        {
            float value = FLOAT_VALUE(1);
            value = fmodf(FLOAT_VALUE(0), value);
            float *destination = FLOAT_DESTINATION();
            *destination = value;
            break;
        }

        case 40:
        {
            unsigned int value;
            if (vm->bits2.alternateRandom)
            {
                const unsigned int limit = INT_VALUE(1);
                value = limit ? NextRandom32(&g_AnimationRandomState) % limit : 0;
            }
            else
            {
                const unsigned int limit = INT_VALUE(1);
                value = limit ? NextRandom32(&g_TextRandomState) % limit : 0;
            }
            *INT_DESTINATION() = value;
            break;
        }
        case 41:
        {
            float value;
            if (vm->bits2.alternateRandom)
                value = NextScaledRandomFloat(&g_AnimationRandomState, FLOAT_VALUE(1));
            else
                value = NextScaledRandomFloat(&g_TextRandomState, FLOAT_VALUE(1));
            float *destination = FLOAT_DESTINATION();
            *destination = value;
            break;
        }
        case 42:
        {
            const float value = FLOAT_VALUE(1);
            float *destination = FLOAT_DESTINATION();
            *destination = AnimationSine(value);
            break;
        }
        case 43:
        {
            const float value = FLOAT_VALUE(1);
            float *destination = FLOAT_DESTINATION();
            *destination = AnimationCosine(value);
            break;
        }
        case 44:
        {
            const float value = FLOAT_VALUE(1);
            float *destination = FLOAT_DESTINATION();
            *destination = AnimationTangent(value);
            break;
        }
        case 45:
        {
            float value = FLOAT_VALUE(1);
            value = acosf(value);
            float *destination = FLOAT_DESTINATION();
            *destination = value;
            break;
        }
        case 46:
        {
            float value = FLOAT_VALUE(1);
            value = atanf(value);
            float *destination = FLOAT_DESTINATION();
            *destination = value;
            break;
        }
        case 47:
        {
            const float value = FLOAT_VALUE(0);
            float *destination = FLOAT_DESTINATION();
            *destination = AddAngles(value, 0.0f);
            break;
        }

        case 85:
            vm->bits.unknown31 = instruction->arguments[0].b;
            break;
        case 68:
            vm->layer = instruction->arguments[0].b;
            break;
        case 80:
            vm->bits.colorMode = instruction->arguments[0].b;
            break;
        case 82:
            vm->bits.unknown30 = instruction->arguments[0].b;
            break;
        case 87:
            vm->bits2.alternateRandom = instruction->arguments[0].b;
            break;
        }
        vm->cursor = reinterpret_cast<AnimationScriptInstruction *>(
            INSTRUCTION_BYTES(instruction) + instruction->size);
    }

update:
    if (vm->angularVelocity.x != 0.0f)
    {
        vm->rotation.x = AddAngles(vm->rotation.x,
            g_AnimationTimeScale * vm->angularVelocity.x);
        vm->bits.rotationDirty = 1;
    }
    if (vm->angularVelocity.y != 0.0f)
    {
        vm->rotation.y = AddAngles(vm->rotation.y,
            g_AnimationTimeScale * vm->angularVelocity.y);
        vm->bits.rotationDirty = 1;
    }
    if (vm->angularVelocity.z != 0.0f)
    {
        vm->rotation.z = AddAngles(vm->rotation.z,
            vm->angularVelocity.z * g_AnimationTimeScale);
        vm->bits.rotationDirty = 1;
    }
    if (vm->scaleGrowth.y != 0.0f)
    {
        vm->bits.scaleDirty = 1;
        vm->scale.y = vm->scaleGrowth.y * g_AnimationTimeScale + vm->scale.y;
    }
    if (vm->scaleGrowth.x != 0.0f)
    {
        vm->scale.x = g_AnimationTimeScale * vm->scaleGrowth.x + vm->scale.x;
        vm->bits.rotationDirty = 1;
        vm->bits.scaleDirty = 1;
    }

    vm->uvScroll.x = vm->uvVelocity.x * g_AnimationTimeScale + vm->uvScroll.x;
    if (vm->uvScroll.x >= 1.0f)
        vm->uvScroll.x -= 1.0f;
    else if (vm->uvScroll.x < 0.0f)
        vm->uvScroll.x += 1.0f;
    vm->uvScroll.y = vm->uvVelocity.y * g_AnimationTimeScale + vm->uvScroll.y;
    if (vm->uvScroll.y >= 1.0f)
        vm->uvScroll.y -= 1.0f;
    else if (vm->uvScroll.y < 0.0f)
        vm->uvScroll.y += 1.0f;

    if (vm->bits.followSharedOffset)
    {
        vm->position.x += g_AnimationSharedOffset.x;
        vm->position.y += g_AnimationSharedOffset.y;
        vm->position.z = g_AnimationSharedOffset.z + vm->position.z;
    }

    if (vm->bits2.screenUv)
    {
        CameraVector corners[4];
        CalculateAnimationQuadByMode(Created(vm), corners);
        StoreScreenUv(&corners[0], &vm->uv[0]);
        StoreScreenUv(&corners[1], &vm->uv[1]);
        StoreScreenUv(&corners[2], &vm->uv[2]);
        StoreScreenUv(&corners[3], &vm->uv[3]);
    }

    if (vm->positionTween.duration)
    {
        if (!vm->bits.placedByPosition)
            vm->origin = StepStageVectorTween(
                reinterpret_cast<StageVectorTween *>(&vm->positionTween));
        else
            vm->position2 = StepStageVectorTween(
                reinterpret_cast<StageVectorTween *>(&vm->positionTween));
    }
    if (vm->colorTween.duration)
    {
        const AnimationColorValue value = StepAnimationColorTween(&vm->colorTween);
        vm->red = static_cast<unsigned char>(value.b);
        vm->green = static_cast<unsigned char>(value.g);
        vm->blue = static_cast<unsigned char>(value.r);
    }
    if (vm->alphaTween.duration)
        vm->alpha = static_cast<unsigned char>(StepAnimationAlphaTween(&vm->alphaTween));
    if (vm->scaleTween.duration)
    {
        vm->scale = StepAnimationScaleTween(&vm->scaleTween);
        vm->bits.scaleDirty = 1;
    }
    if (vm->scale2Tween.duration)
    {
        vm->scale2 = StepAnimationScaleTween(&vm->scale2Tween);
        vm->bits.scale2Dirty = 1;
    }
    if (vm->rotationTween.duration)
    {
        vm->rotation = StepStageVectorTween(
            reinterpret_cast<StageVectorTween *>(&vm->rotationTween));
        vm->bits.rotationDirty = 1;
    }
    if (vm->color2Tween.duration)
    {
        const AnimationColorValue value = StepAnimationColorTween(&vm->color2Tween);
        vm->red2 = static_cast<unsigned char>(value.b);
        vm->green2 = static_cast<unsigned char>(value.g);
        vm->blue2 = static_cast<unsigned char>(value.r);
    }
    if (vm->alpha2Tween.duration)
        vm->alpha2 = static_cast<unsigned char>(StepAnimationAlphaTween(&vm->alpha2Tween));
    if (vm->scrollXTween.duration)
        vm->uvVelocity.x = StepBulletScale(reinterpret_cast<BulletScalarTween *>(&vm->scrollXTween));
    if (vm->scrollYTween.duration)
        vm->uvVelocity.y = StepBulletScale(reinterpret_cast<BulletScalarTween *>(&vm->scrollYTween));

    const int mode = vm->bits.drawMode;
    if (mode == 9)
    {
        const int segments = vm->integerRegisters[0] - 1;
        float angle = vm->rotation.z;
        const float count = static_cast<float>(segments);
        const float angleStep = static_cast<float>(6.283185307179586 / count);
        float coordinate = 0.0f;
        const float coordinateStep = vm->integerRegisters[1] / count;

        CameraVector center;
        center.x = vm->position2.x + vm->origin.x;
        center.y = vm->position2.y + vm->origin.y;
        center.z = vm->position2.z + vm->origin.z;
        CameraVector world;
        world.x = center.x + vm->position.x;
        world.y = vm->position.y + center.y;
        world.z = vm->position.z + center.z;
        if (vm->parent)
        {
            AnimationScriptVm *parent = vm->parent;
            CameraVector offset;
            center.x = parent->position2.x + parent->origin.x;
            center.y = parent->origin.y + parent->position2.y;
            center.z = parent->origin.z + parent->position2.z;
            offset.x = center.x + parent->position.x;
            offset.y = parent->position.y + center.y;
            offset.z = parent->position.z + center.z;
            world.x += offset.x;
            world.y += offset.y;
            world.z += offset.z;
        }
        const D3DCOLOR color = vm->bits.colorMode ? vm->color2 : vm->color;
        AnimationStripVertex *vertex = vm->strip;
        const float depth = static_cast<float>(world.z + 0.0);
        for (int i = 0; i < segments; ++i)
        {
            vertex->color = color;
            vertex->rhw = 1.0f;
            vertex->u = vm->uvScroll.x + vm->uv[0].x;
            vertex->v = coordinate + vm->uvScroll.y;
            vertex->position.SetPolar(angle,
                static_cast<float>(vm->scale.x * 0.5 + vm->scale.y));
            vertex->position.x += world.x;
            vertex->position.y += world.y;
            vertex->position.z = depth;
            ++vertex;
            vertex->color = color;
            vertex->rhw = 1.0f;
            vertex->u = vm->uv[1].x + vm->uvScroll.x;
            vertex->v = coordinate + vm->uvScroll.y;
            vertex->position.SetPolar(angle,
                static_cast<float>(vm->scale.y - vm->scale.x * 0.5));
            vertex->position.x += world.x;
            vertex->position.y += world.y;
            vertex->position.z = depth;
            ++vertex;
            coordinate += coordinateStep;
            angle = AddAngles(angle, angleStep);
        }
        vertex[0] = vm->strip[0];
        vertex[0].v = coordinate + vm->uvScroll.y;
        vertex[1] = vm->strip[1];
        vertex[1].v = coordinate + vm->uvScroll.y;
    }
    else if (mode == 13)
    {
        const int segments = vm->integerRegisters[0];
        float angle = NormalizeAngle(static_cast<float>(
            vm->rotation.z - vm->rotation.x * 0.5));
        const float count = static_cast<float>(segments - 1);
        const float angleStep = vm->rotation.x / count;
        float coordinate = 0.0f;
        const float coordinateStep = vm->integerRegisters[1] / count;

        CameraVector center;
        center.x = vm->origin.x + vm->position2.x;
        center.y = vm->origin.y + vm->position2.y;
        center.z = vm->origin.z + vm->position2.z;
        CameraVector world;
        world.x = center.x + vm->position.x;
        world.y = vm->position.y + center.y;
        world.z = vm->position.z + center.z;
        if (vm->parent)
        {
            AnimationScriptVm *parent = vm->parent;
            CameraVector offset;
            center.x = parent->position2.x + parent->origin.x;
            center.y = parent->origin.y + parent->position2.y;
            center.z = parent->origin.z + parent->position2.z;
            offset.x = center.x + parent->position.x;
            offset.y = parent->position.y + center.y;
            offset.z = parent->position.z + center.z;
            world.x += offset.x;
            world.y += offset.y;
            world.z += offset.z;
        }
        const D3DCOLOR color = vm->bits.colorMode ? vm->color2 : vm->color;
        AnimationStripVertex *vertex = vm->strip;
        const float depth = static_cast<float>(world.z + 0.0);
        for (int i = 0; i < segments; ++i)
        {
            vertex->color = color;
            vertex->rhw = 1.0f;
            vertex->u = vm->uvScroll.x + vm->uv[0].x;
            vertex->v = coordinate + vm->uvScroll.y;
            vertex->position.SetPolar(angle,
                static_cast<float>(vm->scale.x * 0.5 + vm->scale.y));
            vertex->position.x += world.x;
            vertex->position.y += world.y;
            vertex->position.z = depth;
            ++vertex;
            vertex->color = color;
            vertex->rhw = 1.0f;
            vertex->u = vm->uv[1].x + vm->uvScroll.x;
            vertex->v = coordinate + vm->uvScroll.y;
            vertex->position.SetPolar(angle,
                static_cast<float>(vm->scale.y - vm->scale.x * 0.5));
            vertex->position.x += world.x;
            vertex->position.y += world.y;
            vertex->position.z = depth;
            ++vertex;
            coordinate += coordinateStep;
            angle = AddAngles(angle, angleStep);
        }
    }

    if (vm->tickCallback && vm->tickCallback(vm)) return 1;

    StageTimerView &timer = vm->scriptTime;
    timer.previous = timer.current;
    if (*timer.scale > static_cast<double>(0.99f) && *timer.scale < 1.01f)
    {
        timer.fraction = static_cast<float>(timer.fraction + 1.0);
        ++timer.current;
    }
    else
    {
        timer.fraction = *timer.scale + timer.fraction;
        timer.current = static_cast<int>(timer.fraction);
    }
    g_AnimationTimeScale = savedScale;
    return 0;
}
