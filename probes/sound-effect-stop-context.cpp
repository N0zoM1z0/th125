// Compile-only immediate stop-all and indexed pending-stop calls.
#include "PlayerCameraUpdate.hpp"

extern "C" void __stdcall SoundEffectStopProbe(int stopAll, int effect)
{
    if (stopAll)
        StopPlayerCameraSound(-1);
    else
        StopPlayerCameraSound(effect);
}
