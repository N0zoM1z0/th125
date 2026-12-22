#pragma once
#include "AnimationScriptExecute.hpp"

struct AnimationWarpEffect
{
    AnimationStripVertex vertices[33];
    float radius[33];
    float wobble[33];
    float driftX, driftY, unused;
};
typedef char AnimationWarpEffectSize[(sizeof(AnimationWarpEffect) == 0x4b0) ? 1 : -1];

int __fastcall UpdateAnimationWarpEffect(AnimationScriptVm *vm);
int __fastcall DrawAnimationWarpEffect(AnimationScriptVm *vm);
