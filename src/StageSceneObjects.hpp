#pragma once
#include "StageSceneOverlay.hpp"

struct StageSceneObjectView
{
    short unknown000;
    signed char layer;
    unsigned char flags;
    CameraVector position, extents;
};

struct StageScenePrimitiveView
{
    short kind, byteSize, scriptId, vmIndex;
    CameraVector offset;
    float scaleX, scaleY;
};

struct StageSceneInstanceView
{
    short objectIndex;
    unsigned short flags;
    CameraVector offset;
};

typedef char StageSceneObjectLayout[(sizeof(StageSceneObjectView) == 0x1c &&
    sizeof(StageScenePrimitiveView) == 0x1c && sizeof(StageSceneInstanceView) == 0x10) ? 1 : -1];

int __stdcall CullStageSceneObject(const StageSceneObjectView *object,
    const CameraVector *offset, float distanceSquared, const StageOverlayCameraView *camera);
