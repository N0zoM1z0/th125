#include "AnimationScriptExecute.hpp"
#include "AnimationWarpEffect.hpp"
#include "CameraVector.hpp"
#include "AnimationVertexDraw.hpp"
#include "Random.hpp"
#include "TextSurface.hpp"

namespace
{
__forceinline float SignedRandom()
{
    return static_cast<float>(static_cast<float>(NextRandom32(&g_TextRandomState))
        / 2147483648.0 - 1.0);
}

__forceinline float ScaledSignedRandom(float range)
{
    const float unit = SignedRandom();
    return unit * range;
}
}

// The fan has its own out-of-line FSINCOS pair, apart from the camera's.
struct AnimationWarpPoint
{
    float x, y;
    void SetPolar(float angle, float magnitude);
};

void AnimationWarpPoint::SetPolar(float angle, float magnitude)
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

// Builds the wobbling 32-vertex fan used by VM draw mode 10.
int __stdcall BuildAnimationWarpEffect(AnimationScriptVm *vm)
{
    if (vm->strip)
    {
        delete vm->strip;
        vm->strip = 0;
    }
    AnimationWarpEffect *effect = new AnimationWarpEffect;
    vm->strip = reinterpret_cast<AnimationStripVertex *>(effect);
    vm->frameCallback = UpdateAnimationWarpEffect;
    vm->drawCallback = DrawAnimationWarpEffect;

    effect->driftX = SignedRandom() * (1.0f / 120.0f);
    effect->driftY = SignedRandom() * (1.0f / 120.0f);
    float angle = -3.1415927f;

    CameraVector center;
    center.x = vm->origin.x + vm->position.x;
    center.y = vm->position.y + vm->origin.y;
    center.z = vm->position.z + vm->origin.z;
    effect->vertices[0].position = center;
    effect->vertices[0].rhw = 1.0f;
    effect->vertices[0].u = 0.5f;
    effect->vertices[0].v = 0.5f;

    AnimationStripVertex *vertex = effect->vertices + 1;
    float wobble = SignedRandom() * (1.0f / 15.0f);
    for (int i = 1; i < 32; ++i, ++vertex)
    {
        if (angle >= 3.1415927f) angle -= 6.2831855f;
        vertex->rhw = 1.0f;
        CameraVector unit;
        reinterpret_cast<AnimationWarpPoint &>(unit).SetPolar(angle, 0.5f);
        vertex->u = static_cast<float>(unit.x + 0.5);
        vertex->v = static_cast<float>(unit.y + 0.5);
        vertex->position.z = 0.0f;

        effect->radius[i] = static_cast<float>(ScaledSignedRandom(8.0f) + 80.0);
        effect->wobble[i] = wobble;
        wobble += ScaledSignedRandom(1.0f / 30.0f);
        if (wobble < -1.0f / 15.0f) wobble = -1.0f / 15.0f;
        else if (wobble > 1.0f / 15.0f) wobble = 1.0f / 15.0f;

        reinterpret_cast<AnimationWarpPoint &>(vertex->position).SetPolar(angle,
            effect->radius[i]);
        CameraVector offset;
        offset.x = vm->position.x + vm->origin.x;
        offset.y = vm->position.y + vm->origin.y;
        offset.z = vm->position.z + vm->origin.z;
        vertex->position.x += offset.x;
        vertex->position.y += offset.y;
        vertex->position.z += offset.z;
        angle += 6.2831855f / 31.0f;
    }
    return 0;
}

// Scrolls the fan's texture, pulses its rim and follows the VM.
int __fastcall UpdateAnimationWarpEffect(AnimationScriptVm *vm)
{
    float angle = -3.1415927f;
    AnimationWarpEffect *effect = reinterpret_cast<AnimationWarpEffect *>(vm->strip);

    CameraVector center;
    center.x = vm->position.x + vm->origin.x;
    center.y = vm->position.y + vm->origin.y;
    center.z = vm->position.z + vm->origin.z;
    effect->vertices[0].position = center;

    effect->vertices[0].u += effect->driftX;
    if (effect->vertices[0].u < 0.0f)
        for (int k = 0; k < 33; ++k) effect->vertices[k].u += 1.0f;
    effect->vertices[0].v += effect->driftX;
    if (effect->vertices[0].v < 0.0f)
        for (int k = 0; k < 33; ++k) effect->vertices[k].v += 1.0f;
    effect->vertices[0].color = vm->color;

    AnimationStripVertex *const first = effect->vertices + 1;
    AnimationStripVertex *vertex = first;
    for (int i = 1; i < 32; ++vertex, ++i)
    {
        vertex->u += effect->driftX;
        if (vertex->u < 0.0f)
            for (int k = 0; k < 33; ++k) effect->vertices[k].u += 1.0f;
        const float drift = effect->driftX;
        vertex->v += drift;
        if (vertex->v < 0.0f)
            for (int k = 0; k < 33; ++k) effect->vertices[k].v += 1.0f;
        vertex->color = vm->color;
        reinterpret_cast<unsigned char *>(&vertex->color)[3] = 0;

        effect->radius[i] += effect->wobble[i];
        reinterpret_cast<AnimationWarpPoint &>(vertex->position).SetPolar(angle,
            effect->radius[i]);
        CameraVector offset;
        offset.x = vm->position.x + vm->origin.x;
        offset.y = vm->position.y + vm->origin.y;
        offset.z = vm->position.z + vm->origin.z;
        vertex->position.x += offset.x;
        vertex->position.y += offset.y;
        vertex->position.z += offset.z;
        angle += 6.2831855f / 31.0f;
    }
    *vertex = *first;
    return 0;
}

int __fastcall DrawAnimationWarpEffect(AnimationScriptVm *vm)
{
    DrawAnimationVertexFan(reinterpret_cast<CreatedAnimationVmView *>(vm), g_AnimationManager,
        vm->strip, 0x21);
    return 0;
}
