#include "StageSceneObjects.hpp"
#include "StageSceneRenderState.hpp"

namespace
{
struct StageInstanceOwner
{
    unsigned char unknown000[0x18];
    StageSceneInstanceView *instances;
};
struct StageLayerRenderFlagView
{
    unsigned char unknown000[0x4bd64c];
    unsigned char enabled;
};
}

int __stdcall DrawStageSceneLayer(StageScriptView *self, int layer)
{
    StageSceneInstanceView *entry = reinterpret_cast<StageInstanceOwner *>(self)->instances;
    int zWrites = 1;
    StageOverlayView *stage = reinterpret_cast<StageOverlayView *>(self);
    StageOverlayRuntimeView &runtime = Runtime();
    StageOverlayCameraView *camera = &runtime.cameras[2];
    runtime.activeCamera = &camera->view;
    camera->view.Apply();
    Device()->SetViewport(&runtime.activeCamera->viewport);
    runtime.activeCameraIndex = 2;
    reinterpret_cast<StageLayerRenderFlagView *>(g_AnimationManager)->enabled = 1;
    for (; entry->objectIndex >= 0; ++entry)
    {
        StageSceneObjectView *object = reinterpret_cast<StageSceneObjectView *>(self->objects[entry->objectIndex]);
        if (object->layer != layer) continue;
        CameraVector offset;
        offset.x = entry->offset.x;
        offset.y = entry->offset.y;
        offset.z = entry->offset.z;
        if (CullStageSceneObject(object, &offset, stage->distanceSquared, camera))
        {
            ++stage->counters.rejectedObjects;
            entry->flags &= 0xfffe;
            continue;
        }
        object->flags |= 2;
        StageScenePrimitiveView *command = reinterpret_cast<StageScenePrimitiveView *>(object + 1);
        while (command->kind >= 0)
        {
            CreatedAnimationVmView *vm = self->animations + command->vmIndex;
            if (command->kind == 0)
            {
                unsigned int flags = vm->flags;
                if ((flags & 0x1f000000) >= 0x04000000)
                {
                    vm->position.x = command->offset.x + entry->offset.x;
                    vm->position.y = command->offset.y + entry->offset.y;
                    vm->position.z = command->offset.z + entry->offset.z;
                    if (command->scaleX != 0.0f)
                    {
                        flags |= 8;
                        vm->flags = flags;
                        vm->scale040[0] = command->scaleX / vm->sprite->width;
                    }
                    if (command->scaleY != 0.0f)
                    {
                        vm->flags |= 8;
                        vm->scale040[1] = command->scaleY / vm->sprite->height;
                    }
                }
                if (((vm->flags >> 24) & 31) == 8)
                    Fog(TRUE);
                else
                    Fog(FALSE);
                unsigned int disableZ = (vm->flags >> 12) & 1;
                if (disableZ && zWrites)
                {
                    State(D3DRS_ZWRITEENABLE, FALSE);
                    zWrites = 0;
                }
                else if (!disableZ && !zWrites)
                {
                    State(D3DRS_ZWRITEENABLE, TRUE);
                    zWrites = 1;
                }
                RenderAnimationVm(vm, g_AnimationManager);
                ++stage->counters.drawnPrimitives;
            }
            command = reinterpret_cast<StageScenePrimitiveView *>(
                reinterpret_cast<unsigned char *>(command) + command->byteSize);
        }
        entry->flags |= 1;
        ++stage->counters.acceptedObjects;
    }
    if (!zWrites) State(D3DRS_ZWRITEENABLE, TRUE);
    return 0;
}
