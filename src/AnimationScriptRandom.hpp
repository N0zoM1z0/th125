#pragma once
#include "Random.hpp"

float __stdcall NextBulletRandomFloat(TextRandomStateView *state);
float __stdcall NextSignedRandomFloat(TextRandomStateView *state);
float __stdcall NextScaledSignedRandomFloat(TextRandomStateView *state, float range);
float __stdcall NextScaledRandomFloat(TextRandomStateView *state, float range);
