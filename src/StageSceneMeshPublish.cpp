#include "StageSceneMesh.hpp"

namespace
{
struct StageMeshCallbackOwner
{
    unsigned char unknown000[0x4a0];
    StageSceneMesh *mesh;
};
}

void __stdcall PublishStageSceneMesh(StageSceneMesh *mesh)
{
    if (!mesh->rows) return;
    StageSceneMeshVertex *source = mesh->vertices;
    for (int row = 0; row < mesh->rows - 1; ++row)
    {
        StageSceneMeshVertex *destination = static_cast<StageSceneMeshVertex *>(mesh->rowVms[row]->ownedBuffer);
        for (int column = 0; column < mesh->columns; ++column)
        {
            *destination++ = *source;
            *destination++ = source[mesh->columns];
            ++source;
        }
    }
}
int __fastcall StageSceneMeshCallback(CreatedAnimationVmView *vm)
{
    PublishStageSceneMesh(reinterpret_cast<StageMeshCallbackOwner *>(vm)->mesh);
    return 0;
}
