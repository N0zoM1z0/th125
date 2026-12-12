#include "StageSceneMeshGeometry.hpp"

extern "C" void __stdcall StageSceneMeshGeometryProbe(StageSceneMesh *mesh,
    float x, float y, float width, float height, int mode)
{
    if (mode == 1) ResetStageSceneMesh(mesh, x, y, width, height);
    else if (mode == 2) HideStageSceneMesh(mesh);
    else RefreshStageSceneMeshVertices(mesh);
}
