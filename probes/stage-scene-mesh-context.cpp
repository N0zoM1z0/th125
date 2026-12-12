#include "StageSceneMesh.hpp"
#include "AnimationVmLookup.hpp"

extern "C" StageSceneMesh *__stdcall StageSceneMeshProbe(StageSceneMesh *old,
    int mode, int columns, AnimationVmId *id, CreatedAnimationVmView *vm)
{
    if (old) delete old;
    if (mode == 1) return new StageSceneMesh(17, 7);
    if (mode == 2) return new StageSceneMesh(17, 17);
    if (mode == 3) return new StageSceneMesh(16, 16);
    StageSceneMeshCallback(vm);
    return 0;
}
