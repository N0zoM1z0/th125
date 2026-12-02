#include "AnimationQuadUnsnapped.hpp"
#include "AnimationQuadDraw.hpp"

struct UnsnappedQuadMetricsView
{
    unsigned char unknown000[0x60];
    float width, height;
};
struct UnsnappedQuadOffsetView
{
    unsigned char unknown000[0x444];
    CameraVector offset;
};

__forceinline CameraVector AddUnsnappedQuadVector(const CameraVector &a, const CameraVector &b)
{
    CameraVector result = {a.x + b.x, a.y + b.y, a.z + b.z};
    return result;
}

__forceinline void AddUnsnappedParentPosition(CameraVector &position, CreatedAnimationVmView *parent)
{
    CameraVector origin = AddUnsnappedQuadVector(parent->origin, parent->position);
    CameraVector translated = AddUnsnappedQuadVector(origin,
        reinterpret_cast<UnsnappedQuadOffsetView *>(parent)->offset);
    position.x += translated.x;
    position.y += translated.y;
    position.z += translated.z;
}

void __stdcall CalculateUnsnappedAnimationQuad(CreatedAnimationVmView *vm,
    DebugTextVertexView *topLeft, DebugTextVertexView *topRight,
    DebugTextVertexView *bottomLeft, DebugTextVertexView *bottomRight)
{
    UnsnappedQuadMetricsView *metrics = reinterpret_cast<UnsnappedQuadMetricsView *>(vm);
    UnsnappedQuadOffsetView *extra = reinterpret_cast<UnsnappedQuadOffsetView *>(vm);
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
        topLeft->position.x = bottomLeft->position.x =
            vm->position.x + vm->origin.x + extra->offset.x - static_cast<float>(width * 0.5);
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
        topLeft->position.y = topRight->position.y =
            vm->position.y + vm->origin.y + extra->offset.y - halfHeight;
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
        AddUnsnappedParentPosition(topLeft->position, vm->parent);
        AddUnsnappedParentPosition(topRight->position, vm->parent);
        AddUnsnappedParentPosition(bottomLeft->position, vm->parent);
        AddUnsnappedParentPosition(bottomRight->position, vm->parent);
    }
    topLeft->position.z = topRight->position.z = bottomLeft->position.z = bottomRight->position.z =
        vm->position.z + vm->origin.z + extra->offset.z;
}

void __stdcall DrawUnsnappedAnimationVm(AnimationManagerView *manager,
    CreatedAnimationVmView *vm)
{
    CalculateUnsnappedAnimationQuad(vm, &g_DebugTextQuad.vertices[0],
        &g_DebugTextQuad.vertices[1], &g_DebugTextQuad.vertices[2], &g_DebugTextQuad.vertices[3]);
    DrawDebugTextVm(manager, vm, 0);
}
