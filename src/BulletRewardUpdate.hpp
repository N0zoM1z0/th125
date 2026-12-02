#pragma once
#include "BulletReward.hpp"
#include "PlayerLifecycle.hpp"

// Camera fields used by reward collection, separate from the VM/lifecycle view.
struct BulletRewardCameraView
{
    unsigned char unknown000[0x37d0];
    float charge;
    unsigned char unknown37d4[0x3834 - 0x37d4];
    int photoIndex;
    unsigned char unknown3838[0x3844 - 0x3838];
    unsigned int flags;
    unsigned char unknown3848[0x3880 - 0x3848];
    float minimumX, minimumY, unknown3888, maximumX, maximumY;
};
typedef char BulletRewardCameraIndexOffset[(offsetof(BulletRewardCameraView, photoIndex) == 0x3834) ? 1 : -1];
typedef char BulletRewardCameraBoundsOffset[(offsetof(BulletRewardCameraView, minimumX) == 0x3880) ? 1 : -1];

extern "C" CameraVector *__stdcall D3DXVec3Normalize(CameraVector *output,
    const CameraVector *input);
void __stdcall AddBulletRewardCharge(float amount);
int __stdcall UpdateBulletRewards(BulletRewardManagerView *manager);
