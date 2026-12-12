#pragma once
#include "AnimationCreation.hpp"

struct StageSceneMeshVertex
{
    CameraVector position;
    float rhw;
    unsigned int color;
    float u, v;
};
struct StageSceneMesh
{
    int rows, columns;
    AnimationVmId *ids;
    CreatedAnimationVmView **rowVms;
    StageSceneMeshVertex *vertices;
    CameraVector *positions;

    StageSceneMesh(int rowCount, int columnCount);
    ~StageSceneMesh();
};
typedef char StageMeshVertexSize[(sizeof(StageSceneMeshVertex) == 0x1c) ? 1 : -1];
typedef char StageMeshSize[(sizeof(StageSceneMesh) == 0x18) ? 1 : -1];

AnimationVmId __stdcall CreateStageMeshRow(int columns);
void __stdcall PublishStageSceneMesh(StageSceneMesh *mesh);
int __fastcall StageSceneMeshCallback(CreatedAnimationVmView *vm);
