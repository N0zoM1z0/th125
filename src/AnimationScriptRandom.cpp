#include "AnimationScriptRandom.hpp"

float __stdcall NextBulletRandomFloat(TextRandomStateView *state)
{
    return static_cast<float>(static_cast<float>(NextRandom32(state)) / 4294967296.0);
}

float __stdcall NextSignedRandomFloat(TextRandomStateView *state)
{
    return static_cast<float>(static_cast<float>(NextRandom32(state)) / 2147483648.0 - 1.0);
}

float __stdcall NextScaledSignedRandomFloat(TextRandomStateView *state, float range)
{
    float unit = static_cast<float>(static_cast<float>(NextRandom32(state)) / 2147483648.0 - 1.0);
    return unit * range;
}

float __stdcall NextScaledRandomFloat(TextRandomStateView *state, float range)
{
    float unit = static_cast<float>(static_cast<float>(NextRandom32(state)) / 4294967296.0);
    return unit * range;
}
