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
    return a + b;
}

__forceinline void AddUnsnappedParentPosition(CameraVector &position, CreatedAnimationVmView *vm)
{
    CameraVector origin = AddUnsnappedQuadVector(vm->parent->origin, vm->parent->position);
    CameraVector translated = AddUnsnappedQuadVector(origin,
        reinterpret_cast<UnsnappedQuadOffsetView *>(vm->parent)->offset);
    position.x += translated.x;
    position.y += translated.y;
    position.z += translated.z;
}

void __stdcall CalculateUnsnappedAnimationQuad(CreatedAnimationVmView *vm,
    DebugTextVertexView *topLeft, DebugTextVertexView *topRight,
    DebugTextVertexView *bottomLeft, DebugTextVertexView *bottomRight)
{
    float width = reinterpret_cast<UnsnappedQuadMetricsView *>(vm)->width * vm->scale040[0] * vm->scaleX;
    float height = reinterpret_cast<UnsnappedQuadMetricsView *>(vm)->height * vm->scale040[1] * vm->scaleY;
    if (vm->parent && !(vm->flags2 & 0x100))
    {
        CreatedAnimationVmView *parent = vm->parent;
        width = parent->scaleX * parent->scale040[0] * width;
        height = vm->parent->scaleY * vm->parent->scale040[1] * height;
    }
    float halfHeight = static_cast<float>(height * 0.5);
    float halfWidth = static_cast<float>(width * 0.5);
    switch ((vm->flags >> 20) & 3)
    {
    case 0:
        topLeft->position.x = bottomLeft->position.x =
            vm->position.x + vm->origin.x + reinterpret_cast<UnsnappedQuadOffsetView *>(vm)->offset.x - halfWidth;
        topRight->position.x = bottomRight->position.x = topLeft->position.x + width;
        break;
    case 1:
        topLeft->position.x = bottomLeft->position.x =
            vm->position.x + vm->origin.x + reinterpret_cast<UnsnappedQuadOffsetView *>(vm)->offset.x;
        topRight->position.x = bottomRight->position.x =
            vm->position.x + vm->origin.x + reinterpret_cast<UnsnappedQuadOffsetView *>(vm)->offset.x + width;
        break;
    case 2:
        topLeft->position.x = bottomLeft->position.x =
            vm->position.x + vm->origin.x + reinterpret_cast<UnsnappedQuadOffsetView *>(vm)->offset.x - width;
        topRight->position.x = bottomRight->position.x =
            vm->position.x + vm->origin.x + reinterpret_cast<UnsnappedQuadOffsetView *>(vm)->offset.x;
        break;
    }
    switch ((vm->flags >> 22) & 3)
    {
    case 0:
        topLeft->position.y = topRight->position.y =
            vm->position.y + vm->origin.y + reinterpret_cast<UnsnappedQuadOffsetView *>(vm)->offset.y - halfHeight;
        bottomLeft->position.y = bottomRight->position.y = topLeft->position.y + height;
        break;
    case 1:
        topLeft->position.y = topRight->position.y =
            vm->position.y + vm->origin.y + reinterpret_cast<UnsnappedQuadOffsetView *>(vm)->offset.y;
        bottomLeft->position.y = bottomRight->position.y =
            vm->position.y + vm->origin.y + reinterpret_cast<UnsnappedQuadOffsetView *>(vm)->offset.y + height;
        break;
    case 2:
        topLeft->position.y = topRight->position.y =
            vm->position.y + vm->origin.y + reinterpret_cast<UnsnappedQuadOffsetView *>(vm)->offset.y - height;
        bottomLeft->position.y = bottomRight->position.y =
            vm->position.y + vm->origin.y + reinterpret_cast<UnsnappedQuadOffsetView *>(vm)->offset.y;
        break;
    }
    if (vm->parent && !(vm->flags2 & 0x100))
    {
        AddUnsnappedParentPosition(topLeft->position, vm);
        AddUnsnappedParentPosition(topRight->position, vm);
        AddUnsnappedParentPosition(bottomLeft->position, vm);
        AddUnsnappedParentPosition(bottomRight->position, vm);
    }
    topLeft->position.z = topRight->position.z = bottomLeft->position.z = bottomRight->position.z =
        vm->position.z + vm->origin.z + reinterpret_cast<UnsnappedQuadOffsetView *>(vm)->offset.z;
}

void __stdcall DrawUnsnappedAnimationVm(AnimationManagerView *manager,
    CreatedAnimationVmView *vm)
{
    CalculateUnsnappedAnimationQuad(vm, &g_DebugTextQuad.vertices[0],
        &g_DebugTextQuad.vertices[1], &g_DebugTextQuad.vertices[2], &g_DebugTextQuad.vertices[3]);
    DrawDebugTextVm(manager, vm, 0);
}
