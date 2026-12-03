#include "LaserManagerLifecycle.hpp"

extern "C" PlayerCameraLaserScoreView *LaserManagerCreateProbe()
{
    return CreateLaserManager();
}
