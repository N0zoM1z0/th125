#pragma once
#include "BulletRewardUpdate.hpp"

int __stdcall DrawBulletRewards(BulletRewardManagerView *manager);
int __fastcall BulletRewardTickCallback(void *context);
int __fastcall BulletRewardDrawCallback(void *context);
