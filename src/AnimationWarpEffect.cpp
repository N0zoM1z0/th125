#include "AnimationScriptExecute.hpp"
#include "AnimationWarpEffect.hpp"
#include "CameraVector.hpp"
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
        unit.SetPolar(angle, 0.5f);
        vertex->u = static_cast<float>(unit.x + 0.5);
        vertex->v = static_cast<float>(unit.y + 0.5);
        vertex->position.z = 0.0f;

        effect->radius[i] = static_cast<float>(ScaledSignedRandom(8.0f) + 80.0);
        effect->wobble[i] = wobble;
        wobble += ScaledSignedRandom(1.0f / 30.0f);
        if (wobble < -1.0f / 15.0f) wobble = -1.0f / 15.0f;
        else if (wobble > 1.0f / 15.0f) wobble = 1.0f / 15.0f;

        vertex->position.SetPolar(angle, effect->radius[i]);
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
