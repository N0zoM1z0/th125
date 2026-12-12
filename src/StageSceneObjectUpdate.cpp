#include "StageSceneObjects.hpp"
#include "AnimationCreation.hpp"
#include "AnimationRuntime.hpp"

int __stdcall UpdateStageSceneObjects(StageScriptView *self)
{
    for (int index = 0; index < self->file->objectCount; ++index)
    {
        StageSceneObjectView *object = reinterpret_cast<StageSceneObjectView *>(self->objects[index]);
        if (object->flags & 1)
        {
            StageScenePrimitiveView *primitive = reinterpret_cast<StageScenePrimitiveView *>(object + 1);
            int live = 0;
            while (primitive->kind >= 0)
            {
                CreatedAnimationVmView *vm = self->animations + primitive->vmIndex;
                reinterpret_cast<AnimationVmView *>(vm)->Advance();
                if (vm->scriptCursor) ++live;
                primitive = reinterpret_cast<StageScenePrimitiveView *>(
                    reinterpret_cast<unsigned char *>(primitive) + primitive->byteSize);
            }
            if (!live) object->flags &= 0xfe;
        }
    }
    return 0;
}
