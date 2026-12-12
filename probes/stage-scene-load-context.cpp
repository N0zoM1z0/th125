#include "StageSceneLoad.hpp"
#include "StageSceneObjects.hpp"
#include "AnimationCreation.hpp"
#include "AnimationRuntime.hpp"

int __stdcall UpdateStageSceneObjects(StageScriptView *self);
int __stdcall ExecuteStageSceneScript(StageScriptView *self);

extern "C" int __stdcall StageSceneLoadProbe(StageScriptView *self,
    const char *filename, int operation)
{
    if (operation == 0)
        return LoadStageSceneStorage(self, filename) ? -1 : 0;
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
