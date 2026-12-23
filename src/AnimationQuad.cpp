#include "AnimationQuad.hpp"
#include <math.h>

struct AnimationQuadMetricsView
{
    unsigned char unknown000[0x60];
    float width, height;
};
struct AnimationQuadOffsetView
{
    unsigned char unknown000[0x444];
    CameraVector offset;
};

__forceinline CameraVector AddQuadVector(const CameraVector &a, const CameraVector &b)
{
    CameraVector result;
    result.x = a.x + b.x;
    result.y = a.y + b.y;
    result.z = a.z + b.z;
    return result;
}

__forceinline void AddParentQuadPosition(CameraVector &position, CreatedAnimationVmView *parent)
{
    CameraVector origin = AddQuadVector(parent->origin, parent->position);
    CameraVector translated = AddQuadVector(origin,
        reinterpret_cast<AnimationQuadOffsetView *>(parent)->offset);
    position.x += translated.x;
    position.y += translated.y;
    position.z += translated.z;
}

void __stdcall CalculateDebugTextQuad(CreatedAnimationVmView *vm,
    DebugTextVertexView *topLeft, DebugTextVertexView *topRight,
    DebugTextVertexView *bottomLeft, DebugTextVertexView *bottomRight)
{
    AnimationQuadMetricsView *metrics = reinterpret_cast<AnimationQuadMetricsView *>(vm);
    AnimationQuadOffsetView *extra = reinterpret_cast<AnimationQuadOffsetView *>(vm);
    float width = metrics->width * vm->scale040[0] * vm->scaleX;
    float height = metrics->height * vm->scale040[1] * vm->scaleY;
    if (vm->parent && !(vm->flags2 & 0x100))
    {
        width = vm->parent->scaleX * vm->parent->scale040[0] * width;
        height = vm->parent->scaleY * vm->parent->scale040[1] * height;
    }
    float halfHeight = static_cast<float>(height * 0.5);
    switch ((vm->flags >> 20) & 3)
    {
    case 0:
        topLeft->position.x = bottomLeft->position.x = floorf(
            vm->position.x + vm->origin.x + extra->offset.x - static_cast<float>(width * 0.5));
        topRight->position.x = bottomRight->position.x = topLeft->position.x + width;
        break;
    case 1:
        topLeft->position.x = bottomLeft->position.x =
            vm->position.x + vm->origin.x + extra->offset.x;
        topRight->position.x = bottomRight->position.x =
            vm->position.x + vm->origin.x + extra->offset.x + width;
        break;
    case 2:
        topLeft->position.x = bottomLeft->position.x =
            vm->position.x + vm->origin.x + extra->offset.x - width;
        topRight->position.x = bottomRight->position.x =
            vm->position.x + vm->origin.x + extra->offset.x;
        break;
    }
    switch ((vm->flags >> 22) & 3)
    {
    case 0:
        topLeft->position.y = topRight->position.y = floorf(
            vm->position.y + vm->origin.y + extra->offset.y - halfHeight);
        bottomLeft->position.y = bottomRight->position.y = topLeft->position.y + height;
        break;
    case 1:
        topLeft->position.y = topRight->position.y =
            vm->position.y + vm->origin.y + extra->offset.y;
        bottomLeft->position.y = bottomRight->position.y =
            vm->position.y + vm->origin.y + extra->offset.y + height;
        break;
    case 2:
        topLeft->position.y = topRight->position.y =
            vm->position.y + vm->origin.y + extra->offset.y - height;
        bottomLeft->position.y = bottomRight->position.y =
            vm->position.y + vm->origin.y + extra->offset.y;
        break;
    }
    if (vm->parent && !(vm->flags2 & 0x100))
    {
        AddParentQuadPosition(topLeft->position, vm->parent);
        AddParentQuadPosition(topRight->position, vm->parent);
        AddParentQuadPosition(bottomLeft->position, vm->parent);
        AddParentQuadPosition(bottomRight->position, vm->parent);
    }
    topLeft->position.z = topRight->position.z = bottomLeft->position.z = bottomRight->position.z =
        vm->position.z + vm->origin.z + extra->offset.z;
}
