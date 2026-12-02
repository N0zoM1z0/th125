#include "BulletRewardUpdate.hpp"

void __stdcall AddBulletRewardCharge(float amount)
{
    BulletRewardCameraView *camera = reinterpret_cast<BulletRewardCameraView *>(g_PlayerSystem);
    float charge = amount + camera->charge;
    camera->charge = charge;
    if (charge > 1.0f) camera->charge = 1.0f;
}
