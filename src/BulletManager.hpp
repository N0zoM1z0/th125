#pragma once
#include "BulletUpdate.hpp"

int __stdcall UpdateBulletManager(BulletManagerTransformView *manager);
int __stdcall DrawBulletBucket(BulletManagerTransformView *manager, int bucket);
int __fastcall BulletManagerTickCallback(void *context);
int __fastcall BulletManagerDrawCallback(void *context);
void __stdcall DrawBulletAnimation(CreatedAnimationVmView *vm, AnimationManagerView *manager);
