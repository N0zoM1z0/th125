#include "StageSceneMesh.hpp"
#include "AnimationIdCollection.hpp"
#include "AnimationVmLookup.hpp"
#include "MainRuntime.hpp"
#include <stdlib.h>

namespace
{
struct StageMeshRuntime
{
    unsigned char unknown000[0x1ac];
    IDirect3DSurface9 *surface;
};
struct StageMeshRowHooks
{
    unsigned char unknown000[0x494];
    int (__fastcall *callback)(CreatedAnimationVmView *);
    unsigned char unknown498[8];
    StageSceneMesh *mesh;
};
typedef char StageMeshHookOffset[(offsetof(StageMeshRowHooks, mesh) == 0x4a0) ? 1 : -1];
}

StageSceneMesh::StageSceneMesh(int rowCount, int columnCount)
{
    if (!reinterpret_cast<StageMeshRuntime &>(g_MainRuntime).surface)
    {
        rows = columns = 0;
        ids = 0;
        rowVms = 0;
        vertices = 0;
        positions = 0;
        return;
    }
    rows = rowCount;
    columns = columnCount;
    // The original allocates four bytes per row minus one byte; only
    // rows - 1 entries are initialized or used by the mesh strip.
    size_t rowBytes = static_cast<size_t>(rowCount) * 4 - 1;
    ids = static_cast<AnimationVmId *>(malloc(rowBytes));
    rowVms = static_cast<CreatedAnimationVmView **>(malloc(rowBytes));
    vertices = static_cast<StageSceneMeshVertex *>(malloc(static_cast<size_t>(rowCount) * columnCount * sizeof(StageSceneMeshVertex)));
    positions = static_cast<CameraVector *>(malloc(static_cast<size_t>(rowCount) * columnCount * sizeof(CameraVector)));
    for (int row = 0; row < rows - 1; ++row)
    {
        ids[row] = CreateStageMeshRow(columnCount);
        AnimationVmId *id = &ids[row];
        CreatedAnimationVmView *vm = reinterpret_cast<CreatedAnimationVmView *>(FindAnimationVm(g_AnimationManager, *id));
        if (!vm) id->value = 0;
        rowVms[row] = vm;
        reinterpret_cast<StageMeshRowHooks *>(rowVms[row])->callback = StageSceneMeshCallback;
        reinterpret_cast<StageMeshRowHooks *>(rowVms[row])->mesh = this;
        rowVms[row]->flags &= ~0xe0u;
    }
}
StageSceneMesh::~StageSceneMesh()
{
    ReleaseAnimationIdCollection(reinterpret_cast<AnimationIdCollectionView *>(this));
}
