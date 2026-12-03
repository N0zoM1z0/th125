#pragma once
#include "AnimationVmLookup.hpp"

void __stdcall SetAnimationInterruptById(AnimationVmId id, short interrupt);
void __stdcall RunAnimationInterruptById(AnimationVmId id, short interrupt);
void __stdcall RetireAnimationVmById(AnimationVmId id);
