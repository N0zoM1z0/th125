#include "StageSceneScript.hpp"
#include "StageSceneObjects.hpp"
#include "StageSceneMeshGeometry.hpp"
#include "StageSceneRenderState.hpp"
#include "SceneCompletionTiming.hpp"
#include "AngleMath.hpp"
#include "Random.hpp"
#include <math.h>

int __stdcall UpdateStageSceneObjects(StageScriptView *self);

extern "C" CameraVector *WINAPI D3DXVec3Normalize(CameraVector *out,
    const CameraVector *in);

namespace
{
struct StageUpdateView
{
    unsigned char unknown000[0x1cc];
    CreatedAnimationVmView scriptVms[8];
    unsigned char unknown27ac[8];
    unsigned int tint;
    int accent;
    unsigned char unknown27bc[0x18];
    CreatedAnimationVmView auxiliaryVms[3];
    unsigned char unknown358[0x3630 - 0x3608];
    int age;
    StageSceneMesh *mesh;
    float minimumRadius, radius;
    unsigned int unknown3640;
    float phaseX, phaseY;
    int mode;
    unsigned char unknown3650[0x14];
    StageOverlayCameraView camera;
};
typedef char StageUpdateLayout[(offsetof(StageUpdateView, scriptVms) == 0x1cc &&
    offsetof(StageUpdateView, auxiliaryVms) == 0x27d4 &&
    offsetof(StageUpdateView, age) == 0x3630 &&
    offsetof(StageUpdateView, mesh) == 0x3634 &&
    offsetof(StageUpdateView, camera) == 0x3664) ? 1 : -1];

const double kColumnWaveStep = static_cast<double>(0.6684240102767944f);
const double kRowWaveStep = static_cast<double>(1.4959965944290161f);
const double kPhaseXStep = static_cast<double>(0.04908738657832146f);
const double kPhaseYStep = static_cast<double>(0.039269909262657166f);
const double kSphereYStep = static_cast<double>(0.6981317400932312f);
const double kQuarterTurn = static_cast<double>(1.5707963705062866f);
const double kPi = static_cast<double>(3.1415927410125732f);
__forceinline float StageSine(float angle)
{
    return static_cast<float>(sin(static_cast<double>(angle)));
}
}

// Update the stage script, publish the camera, and deform the active mesh.
int __stdcall UpdateStageSceneStorage(StageScriptView *self)
{
    if (self->flags & 8) return 1;
    if ((self->flags & 4) && self->delay.current >= 60) return 1;

    StageUpdateView &stage = *reinterpret_cast<StageUpdateView *>(self);
    stage.camera.view.scaleX = 0.0f;
    stage.camera.view.scaleY = 0.0f;
    CameraVector displacement;
    displacement.x = 0;
    displacement.y = 0;
    displacement.z = 0;
    stage.camera.updateOffset = displacement;
    D3DXVec3Normalize(&stage.camera.view.unknown024, &stage.camera.view.direction);
    stage.tint = 0x00808080;
    if (!(self->flags & 4) || self->delay.current < 30)
    {
        UpdateStageSceneObjects(self);
        ExecuteStageSceneScript(self);
        CreatedAnimationVmView *vm = stage.scriptVms;
        for (int remaining = 8; remaining; ++vm, --remaining)
            reinterpret_cast<AnimationVmView *>(vm)->Advance();
        if (stage.accent)
        {
            float scale = g_AnimationTimeScale;
            g_AnimationTimeScale = 1.0f;
            reinterpret_cast<AnimationVmView *>(&stage.auxiliaryVms[0])->Advance();
            reinterpret_cast<AnimationVmView *>(&stage.auxiliaryVms[1])->Advance();
            reinterpret_cast<AnimationVmView *>(&stage.auxiliaryVms[2])->Advance();
            g_AnimationTimeScale = scale;
        }
    }
    stage.accent = 0;
    Runtime().cameras[2] = stage.camera;

    if (stage.mesh)
    {
        if (g_SceneCompletionTiming && (g_SceneCompletionTiming->flags & 1))
        {
            HideStageSceneMesh(stage.mesh);
            ++stage.age;
            return 1;
        }
        for (int row = 0; row < stage.mesh->rows - 1; ++row)
            stage.mesh->rowVms[row]->flags |= 2u;

        CameraVector *position = stage.mesh->positions;
        StageSceneMeshVertex *vertex;
        float phaseX = stage.phaseX;
        float phaseY = stage.phaseY;
        if (stage.mode == 1)
        {
            ResetStageSceneMesh(stage.mesh, -192.0f, 0.0f, 384.0f, 128.0f);
            vertex = stage.mesh->vertices;
            for (int row = 0; row < stage.mesh->rows; ++row)
            {
                if (stage.mesh->columns > 0)
                {
                    float sineY = StageSine(phaseY);
                    for (int column = 0; column < stage.mesh->columns; ++column, ++position, ++vertex)
                    {
                        reinterpret_cast<unsigned char *>(&vertex->color)[3] = 0xc0;
                        float amplitude = static_cast<float>(24.0 - column * 24.0 / (stage.mesh->columns - 1));
                        displacement.x = amplitude * StageSine(phaseX);
                        displacement.y = amplitude * sineY;
                        if (row && column && row != stage.mesh->rows - 1 &&
                            column != stage.mesh->columns - 1)
                        {
                            vertex->position.x += displacement.x;
                            vertex->position.y += displacement.y;
                            vertex->position.z = 0;
                            position->z = 0;
                        }
                        phaseX = NormalizeAngle(static_cast<float>(phaseX + kColumnWaveStep));
                    }
                }
                phaseY = NormalizeAngle(static_cast<float>(phaseY - kRowWaveStep));
            }
            stage.phaseX = NormalizeAngle(static_cast<float>(stage.phaseX + kPhaseXStep));
            stage.phaseY = NormalizeAngle(static_cast<float>(stage.phaseY + kPhaseYStep));
        }
        else if (stage.mode == 2)
        {
            float radius = stage.radius;
            if (stage.minimumRadius < stage.radius)
                stage.radius = static_cast<float>(stage.radius - 2.0);
            float diameter = static_cast<float>(radius * 2.0);
            ResetStageSceneMesh(stage.mesh, -radius, static_cast<float>(224.0 - radius), diameter, diameter);
            vertex = stage.mesh->vertices;
            for (int row = 0; row < stage.mesh->rows; ++row)
            {
                double radiusSquared = static_cast<double>(radius) * radius;
                for (int column = 0; column < stage.mesh->columns; ++column, ++position, ++vertex)
                {
                    displacement.x = static_cast<float>(position->x - 224.0);
                    displacement.y = static_cast<float>(position->y - 240.0);
                    displacement.z = position->z - displacement.z;
                    CameraVector direction = displacement;
                    float distance = displacement.x * displacement.x + displacement.y * displacement.y;
                    float radial = static_cast<float>(radiusSquared - distance);
                    if (radial >= 0.0f)
                    {
                        radial = static_cast<float>(radial / radiusSquared);
                        vertex->color = 0xffffffffu;
                        unsigned char *color = reinterpret_cast<unsigned char *>(&vertex->color);
                        color[3] = 0x60;
                        color[2] = static_cast<unsigned char>(static_cast<int>(255.0 - (255 - color[2]) * radial));
                        color[1] = static_cast<unsigned char>(static_cast<int>(255.0 - (255 - color[1]) * radial));
                        color[0] = static_cast<unsigned char>(static_cast<int>(255.0 - (255 - color[0]) * radial));
                        float magnitude = static_cast<float>(radial * 32.0);
                        D3DXVec3Normalize(&direction, &direction);
                        direction.x *= magnitude;
                        direction.y *= magnitude;
                        direction.z *= magnitude;
                        direction.x = static_cast<float>(StageSine(phaseX) * radial * 8.0 + direction.x);
                        direction.y = static_cast<float>(StageSine(phaseY) * radial * 8.0 + direction.y);
                        vertex->position.x += direction.x;
                        vertex->position.y += direction.y;
                        vertex->position.z = 0;
                        position->z = 0;
                    }
                    else
                        reinterpret_cast<unsigned char *>(&vertex->color)[3] = 0;
                    phaseX = NormalizeAngle(static_cast<float>(phaseX + kQuarterTurn));
                    phaseY = NormalizeAngle(static_cast<float>(phaseY - kSphereYStep));
                }
            }
            stage.phaseX = NormalizeAngle(static_cast<float>(stage.phaseX + kPhaseXStep));
            float random = static_cast<float>(NextRandom32(&g_TextRandomState) * (1.0 / 4294967296.0));
            float step = static_cast<float>(random * kPi / 40.0 + kPhaseYStep);
            stage.phaseY = NormalizeAngle(static_cast<float>(step + stage.phaseY));
        }
    }
    ++stage.age;
    return 1;
}
