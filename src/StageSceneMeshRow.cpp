#include "StageSceneMesh.hpp"
#include "AnimationVmLookup.hpp"
#include "MainRuntime.hpp"
#include <stdlib.h>

namespace
{
struct StageMeshRuntime
{
    unsigned char unknown000[0x588];
    AnimationDocumentView *animation;
};
struct StageMeshRow
{
    unsigned char unknown000[0x404];
    int pointCount;
};
}

AnimationVmId __stdcall CreateStageMeshRow(int columns)
{
    AnimationVmId id;
    id = CreateDocumentAnimation(reinterpret_cast<StageMeshRuntime &>(g_MainRuntime).animation,
        82, 29, 0, 0);
    CreatedAnimationVmView *vm = reinterpret_cast<CreatedAnimationVmView *>(FindAnimationVm(g_AnimationManager, id));
    if (!vm) id.value = 0;
    StageSceneMeshVertex *vertices = static_cast<StageSceneMeshVertex *>(
        malloc(static_cast<size_t>(columns) * 2 * sizeof(StageSceneMeshVertex)));
    vm->ownedBuffer = vertices;
    if (columns > 2)
    {
        vm->flags = (vm->flags & 0xecffffffu) | 0x0c000000u;
        reinterpret_cast<StageMeshRow *>(vm)->pointCount = columns;
        int count = static_cast<int>(static_cast<unsigned int>(columns) * 2);
        if (count > 0)
        {
            do
            {
                vertices->position.z = 0.0f;
                vertices->rhw = 1.0f;
                vertices->color = 0xffffffffu;
                ++vertices;
            } while (--count);
        }
    }
    else
        vm->flags &= 0xe0ffffffu;
    return id;
}
