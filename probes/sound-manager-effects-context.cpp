#include "SoundEffectInit.hpp"

int __stdcall ResetSoundManagerEffects(SoundEffectInitView *self);

extern "C" int __stdcall SoundManagerEffectsProbe(SoundEffectInitView *self)
{
    return ResetSoundManagerEffects(self);
}
