#pragma once
#include "AnimationVmLookup.hpp"

CreatedAnimationVmView *__stdcall FindAnimationVmChildByScript(CreatedAnimationVmView *root, int script);
AnimationVmId __stdcall FindAnimationVmIdByScript(AnimationVmId &root, int script);
CreatedAnimationVmView *__stdcall ResolveAnimationVmChildByScript(AnimationVmId &root, int script);
