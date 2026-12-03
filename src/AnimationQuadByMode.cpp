#include "AnimationQuadByMode.hpp"
#include "AnimationQuadRotation.hpp"
#include "AnimationQuadUnsnapped.hpp"

// The three geometry helpers touch only the position prefix of each corner.
static __forceinline DebugTextVertexView *QuadCorner(CameraVector &position)
{
    return reinterpret_cast<DebugTextVertexView *>(&position);
}

void __stdcall CalculateAnimationQuadByMode(CreatedAnimationVmView *vm, CameraVector *quad)
{
    switch ((vm->flags >> 24) & 0x1f)
    {
    case 0:
        CalculateDebugTextQuad(vm,
            QuadCorner(quad[0]),
            QuadCorner(quad[1]),
            QuadCorner(quad[2]),
            QuadCorner(quad[3]));
        break;
    case 1:
        CalculateRotatedAnimationQuad(vm,
            QuadCorner(quad[0]),
            QuadCorner(quad[1]),
            QuadCorner(quad[2]),
            QuadCorner(quad[3]));
        break;
    case 2:
    case 3:
        CalculateUnsnappedAnimationQuad(vm,
            QuadCorner(quad[0]),
            QuadCorner(quad[1]),
            QuadCorner(quad[2]),
            QuadCorner(quad[3]));
        break;
    }
}
