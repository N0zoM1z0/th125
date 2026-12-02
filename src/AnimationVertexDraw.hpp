#pragma once
#include "AnimationCreation.hpp"
#include "AnimationRuntime.hpp"

int __stdcall DrawAnimationVertexStrip(CreatedAnimationVmView *vm,AnimationManagerView *manager,void *buffer,unsigned int count);
int __stdcall DrawAnimationVertexFan(CreatedAnimationVmView *vm,AnimationManagerView *manager,void *buffer,unsigned int count);
