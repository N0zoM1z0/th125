#include "BulletManager.hpp"
#include "CallbackTask.hpp"
extern "C" TaskCallback g_BulletManagerCallbacks[2] = {
    BulletManagerTickCallback, BulletManagerDrawCallback
};
extern "C" int __stdcall BulletManagerProbe(BulletManagerTransformView *manager, int bucket)
{
    int result = UpdateBulletManager(manager);
    result += DrawBulletBucket(manager, bucket);
    return result + g_BulletManagerCallbacks[bucket & 1](manager);
}
