#pragma once
#include "AnimationQuad.hpp"
#include "AnimationRuntime.hpp"

void __stdcall CalculateRotatedAnimationQuad(CreatedAnimationVmView *vm,
    DebugTextVertexView *topLeft, DebugTextVertexView *topRight,
    DebugTextVertexView *bottomLeft, DebugTextVertexView *bottomRight);
void __stdcall DrawRotatedAnimationVm(AnimationManagerView *manager,
    CreatedAnimationVmView *vm);
