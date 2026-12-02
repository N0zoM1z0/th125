#pragma once
#include "AnimationQuad.hpp"
#include "AnimationRuntime.hpp"

void __stdcall CalculateUnsnappedAnimationQuad(CreatedAnimationVmView *vm,
    DebugTextVertexView *topLeft, DebugTextVertexView *topRight,
    DebugTextVertexView *bottomLeft, DebugTextVertexView *bottomRight);
void __stdcall DrawUnsnappedAnimationVm(AnimationManagerView *manager,
    CreatedAnimationVmView *vm);
