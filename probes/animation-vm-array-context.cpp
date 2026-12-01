#include "AnimationVmArrayOwner.hpp"
#include <new>

extern "C" AnimationVmArrayOwnerView *__stdcall ConstructAnimationVmArrayProbe(void *storage)
{
    return new (storage) AnimationVmArrayOwnerView;
}
