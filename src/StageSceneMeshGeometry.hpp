#pragma once
#include "StageSceneMesh.hpp"

void __stdcall ResetStageSceneMesh(StageSceneMesh *mesh, float x, float y,
    float width, float height);
void __stdcall RefreshStageSceneMeshVertices(StageSceneMesh *mesh);
void __stdcall HideStageSceneMesh(StageSceneMesh *mesh);
