#include "StageSceneScript.hpp"
#include "StageSceneObjects.hpp"
#include "StageSceneMesh.hpp"
#include "AnimationRuntime.hpp"
#include "StageSceneLoad.hpp"

int __stdcall UpdateStageSceneObjects(StageScriptView *self);

// Preserve the original stage update sequence and the observed VM array.
extern "C" int __stdcall StageSceneScriptProbe(StageScriptView *self, const char *filename, int operation)
{
    if (operation == 0) return LoadStageSceneStorage(self, filename);
    if (self->flags & 8) return 1;
    if (!(self->flags & 4) || self->delay.current < 30)
    {
        UpdateStageSceneObjects(self);
        ExecuteStageSceneScript(self);
        CreatedAnimationVmView *vm = reinterpret_cast<CreatedAnimationVmView *>(
            reinterpret_cast<unsigned char *>(self) + 0x1cc);
        for (int remaining = 8; remaining; ++vm, --remaining)
            reinterpret_cast<AnimationVmView *>(vm)->Advance();
    }
    return 1;
}
