#include "StageSceneMeshGeometry.hpp"

// Reset both the deformable vertex grid and its undeformed position grid.
// The grid traverses the Y axis within each row and the X axis between rows.
void __stdcall ResetStageSceneMesh(StageSceneMesh *mesh, float x, float y,
    float width, float height)
{
    if (!mesh->rows) return;
    CameraVector position;
    position.x = static_cast<float>(x + 192.0 + 128.0);
    float originY = static_cast<float>(y + 16.0);
    position.y = originY;
    position.z = 0.0f;
    float stepX = width / static_cast<int>(static_cast<unsigned int>(mesh->rows) - 1);
    float stepY = height / static_cast<int>(static_cast<unsigned int>(mesh->columns) - 1);
    CameraVector *source = mesh->positions;
    StageSceneMeshVertex *vertex = mesh->vertices;
    for (int row = 0; row < mesh->rows; ++row)
    {
        for (int column = 0; column < mesh->columns; ++column, ++source, ++vertex)
        {
            *source = position;
            vertex->position = position;
            vertex->u = static_cast<float>(source->x / 640.0);
            vertex->v = static_cast<float>(source->y / 480.0);
            if (vertex->u < 0.0f) vertex->u = 0.0f;
            if (vertex->v < 0.0f) vertex->v = 0.0f;
            vertex->color = 0xffffffffu;
            vertex->rhw = 1.0f;
            position.y += stepY;
        }
        position.y = originY;
        position.x += stepX;
    }
    PublishStageSceneMesh(mesh);
}

void __stdcall RefreshStageSceneMeshVertices(StageSceneMesh *mesh)
{
    if (!mesh->rows) return;
    StageSceneMeshVertex *vertex = mesh->vertices;
    CameraVector *source = mesh->positions;
    for (int row = 0; row < mesh->rows; ++row)
    {
        for (int column = 0; column < mesh->columns; ++column, ++source, ++vertex)
        {
            vertex->position = *source;
            vertex->u = static_cast<float>(source->x / 640.0);
            vertex->v = static_cast<float>(source->y / 480.0);
            if (vertex->u < 0.0f) vertex->u = 0.0f;
            if (vertex->v < 0.0f) vertex->v = 0.0f;
        }
    }
}

void __stdcall HideStageSceneMesh(StageSceneMesh *mesh)
{
    for (int row = 0; row < mesh->rows - 1; ++row)
        mesh->rowVms[row]->flags &= ~2u;
}
