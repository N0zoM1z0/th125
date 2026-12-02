#pragma once
#include "AnimationQuad.hpp"
#include "AnimationRuntime.hpp"

void __stdcall ApplyAnimationQuadState(AnimationManagerView *manager,
    CreatedAnimationVmView *vm);
int __stdcall AppendAnimationQuad(AnimationManagerView *manager,
    const DebugTextQuadView *quad);
