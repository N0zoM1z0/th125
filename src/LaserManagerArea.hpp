#pragma once
#include "CameraVector.hpp"

int __stdcall ApplyLaserArea(const CameraVector *center, float radius, unsigned int flags);
int __stdcall TransitionActiveLasers(int emitRewards);
