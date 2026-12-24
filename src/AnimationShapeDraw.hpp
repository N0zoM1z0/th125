#pragma once
#include "AnimationRuntime.hpp"

// Flat-coloured primitives drawn straight from the manager's vertex buffer.
int __stdcall DrawAnimationShape14(AnimationManagerView *manager, float x, float y,
    float width, float height, float angle, unsigned int color);
int __stdcall DrawAnimationShape18(AnimationManagerView *manager, float x, float y,
    float width, float height, float angle, unsigned int color, unsigned int color2);
