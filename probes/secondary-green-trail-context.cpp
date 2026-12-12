#include "SecondaryGreenTrailEffect.hpp"
#include "Random.hpp"
#include "StageTween.hpp"

extern "C" unsigned int __stdcall SecondaryGreenTrailProbe(int operation,
    CreatedAnimationVmView *vm, const CameraVector *position, TextRandomStateView *random,
    StageTimerView *timer, int frame, SecondaryGreenTrailInitializer *initialize)
{
    if (operation == 1) return NextRandom32(random);
    if (operation == 2) { SetStageTimer(timer, frame); return 0; }
    if (operation == 3) { *initialize = InitializeSecondaryGreenTrailEffect; return 0; }
    return InitializeSecondaryGreenTrailEffect(vm, position);
}
