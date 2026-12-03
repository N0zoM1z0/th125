#pragma once
#include "AnimationVmLookup.hpp"

AnimationVmView *__stdcall ResolveAnimationVmId(AnimationVmId &id);
void __stdcall SetAnimationVmPositionById(AnimationVmId id, const CameraVector &position);
void __stdcall SetAnimationVmPositionFromHandle(const AnimationVmId &id, const CameraVector &position);
